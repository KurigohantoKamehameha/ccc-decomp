// Movies: takes the packets of a PSMF file apart and has the pictures and the sound in them decoded.
// The game does the rest: it reads the file, keeps picture and sound together and shows the pictures.
#include "../codec/codec.h"
#include "../platform/platform.h"
#include "../settings.h"
#include "kernel.h"

#include <stdlib.h>
#include <string.h>

#define PACKET 0x800
// What the PSP keeps for each packet besides its data
#define PACKET_EXTRA 104
#define WORK_SIZE 0x10000
#define SOUND_UNIT 2112
#define SOUND_HEADER 8
#define SOUND_SAMPLES 2048
#define PICTURE_EXTRA 128
#define FORMAT_8888 3
#define NO_TIME (-1)
#define MAX_MARKS 1024
#define ERROR_NO_DATA ((int)0x80618001)
#define ERROR_BAD_VALUE ((int)0x806101FE)
#define ERROR_NO_MEMORY ((int)0x80610022)
#define ERROR_DECODE ((int)0x80628002)

enum {
    CODE_PACK = 0xBA,
    CODE_END = 0xB9,
    CODE_SOUND = 0xBD,
    CODE_PICTURES = 0xE0
};

typedef int (*ReadFunc)(void *to, int packets, void *argument);

typedef struct Mark {
    int64_t at;
    int time;
} Mark;

// The data of one kind, put together again from the packets. Positions count from the start of the movie.
typedef struct Stream {
    uint8_t *data;
    int capacity;
    int size;
    int64_t start;
    int64_t lastUnit;
    int searched;
    Mark marks[MAX_MARKS];
    int markCount;
    uint8_t *unit;
    int unitCapacity;
    int unitSize;
} Stream;

typedef struct AccessUnit {
    int timeHigh;
    int time;
} AccessUnit;

static struct {
    uint8_t *packets;
    int capacity;
    ReadFunc read;
    void *argument;
    int first;
    int count;
} s_Ring;

static Stream s_Pictures;
static Stream s_Sound;
static int s_PacketsLeft;
static VideoCodec *s_VideoCodec;
static Codec *s_SoundCodec;
static int s_PixelFormat = FORMAT_8888;
static CodecPicture s_Last;

static void Reserve(uint8_t **data, int *capacity, int size)
{
    if (size <= *capacity)
        return;
    *capacity = size * 2;
    *data = realloc(*data, *capacity);
    if (!*data)
        Platform_Fatal("no memory for the movie");
}

static void Clear(Stream *stream)
{
    free(stream->data);
    free(stream->unit);
    memset(stream, 0, sizeof(*stream));
    stream->lastUnit = -1;
}

static unsigned int ReadBig(const uint8_t *from, int size)
{
    unsigned int value = 0;
    while (size--)
        value = value << 8 | *from++;
    return value;
}

static void AddData(Stream *stream, const uint8_t *data, int size, int time)
{
    if (size <= 0)
        return;
    if (stream->markCount == MAX_MARKS) {
        memmove(stream->marks, stream->marks + 1, (MAX_MARKS - 1) * sizeof(stream->marks[0]));
        stream->markCount--;
    }
    stream->marks[stream->markCount].at = stream->start + stream->size;
    stream->marks[stream->markCount++].time = time;
    Reserve(&stream->data, &stream->capacity, stream->size + size);
    memcpy(stream->data + stream->size, data, size);
    stream->size += size;
}

static void AddPart(int code, const uint8_t *part, int size)
{
    const int headerSize = size >= 9 ? 9 + part[8] : size;
    int time = NO_TIME;
    if (headerSize > size)
        return;
    if (part[7] & 0x80 && headerSize >= 14)
        time = (int)((part[9] >> 1 & 7u) << 30 | (unsigned int)part[10] << 22 | (part[11] >> 1) << 15 | part[12] << 7 |
                     part[13] >> 1);
    if (code == CODE_PICTURES)
        AddData(&s_Pictures, part + headerSize, size - headerSize, time);
    else
        // Four more bytes say which of the sound tracks this is; the game's movies have one.
        AddData(&s_Sound, part + headerSize + 4, size - headerSize - 4, time);
}

// Moves the oldest packet of the ring into the streams. Returns 0 when there is none.
static int TakePacket(void)
{
    const uint8_t *packet = s_Ring.packets + s_Ring.first * PACKET;
    int at = 0;
    if (!s_Ring.count)
        return 0;
    while (at + 6 <= PACKET && ReadBig(packet + at, 3) == 1 && packet[at + 3] != CODE_END) {
        const int code = packet[at + 3];
        int size;
        if (code == CODE_PACK) {
            at += 14 + (at + 13 < PACKET ? packet[at + 13] & 7 : 0);
            continue;
        }
        size = 6 + ReadBig(packet + at + 4, 2);
        if (at + size > PACKET)
            break;
        if (code == CODE_PICTURES || code == CODE_SOUND)
            AddPart(code, packet + at, size);
        at += size;
    }
    s_Ring.first = (s_Ring.first + 1) % s_Ring.capacity;
    s_Ring.count--;
    s_PacketsLeft--;
    return 1;
}

// The size of the first picture's data, which ends where the next one begins, or 0.
static int FindPictureEnd(Stream *stream)
{
    static const uint8_t start[5] = {0, 0, 0, 1, 9};
    int at;
    for (at = stream->searched < 5 ? 5 : stream->searched; at + 5 <= stream->size; at++) {
        if (stream->data[at + 3] == 1 && !memcmp(stream->data + at, start, sizeof(start))) {
            stream->searched = 0;
            return at;
        }
    }
    stream->searched = at;
    return 0;
}

static int FindSoundEnd(Stream *stream)
{
    int size;
    if (stream->size < SOUND_HEADER)
        return 0;
    size = SOUND_HEADER + (ReadBig(stream->data + 2, 2) & 0x3FF) * 8 + 8;
    return size <= stream->size ? size : 0;
}

// A time belongs to the first unit that begins in its part.
static int GetTime(Stream *stream)
{
    int time = NO_TIME;
    int i;
    for (i = 0; i < stream->markCount && stream->marks[i].at <= stream->start; i++) {
        if (stream->marks[i].at > stream->lastUnit)
            time = stream->marks[i].time;
        else
            time = NO_TIME;
    }
    if (i > 1) {
        stream->markCount -= i - 1;
        memmove(stream->marks, stream->marks + i - 1, stream->markCount * sizeof(stream->marks[0]));
    }
    return time;
}

static int TakeUnit(Stream *stream, int (*findEnd)(Stream *), AccessUnit *out)
{
    int size;
    while (!(size = findEnd(stream))) {
        if (TakePacket())
            continue;
        if (s_PacketsLeft > 0 || !stream->size)
            return ERROR_NO_DATA;
        size = stream->size;
        break;
    }
    out->timeHigh = 0;
    out->time = GetTime(stream);
    Reserve(&stream->unit, &stream->unitCapacity, size + CODEC_PADDING);
    memcpy(stream->unit, stream->data, size);
    memset(stream->unit + size, 0, CODEC_PADDING);
    stream->unitSize = size;
    stream->lastUnit = stream->start;
    stream->start += size;
    stream->size -= size;
    memmove(stream->data, stream->data + size, stream->size);
    return 0;
}

int sceMpegInit(void)
{
    return 0;
}

int sceMpegFinish(void)
{
    return 0;
}

int sceMpegRingbufferQueryMemSize(int packets)
{
    return packets * (PACKET + PACKET_EXTRA);
}

int sceMpegRingbufferConstruct(void *ring, int packets, void *data, int size, ReadFunc read, void *argument)
{
    (void)ring;
    if (size < sceMpegRingbufferQueryMemSize(packets))
        return ERROR_NO_MEMORY;
    memset(&s_Ring, 0, sizeof(s_Ring));
    s_Ring.packets = data;
    s_Ring.capacity = packets;
    s_Ring.read = read;
    s_Ring.argument = argument;
    return 0;
}

int sceMpegRingbufferDestruct(void *ring)
{
    (void)ring;
    memset(&s_Ring, 0, sizeof(s_Ring));
    return 0;
}

// The game takes an empty ring for the end, so what waits in the streams still counts as a packet.
int sceMpegRingbufferAvailableSize(void *ring)
{
    int used = s_Ring.count;
    (void)ring;
    if (s_Pictures.size || s_Sound.size)
        used++;
    return used < s_Ring.capacity ? s_Ring.capacity - used : 0;
}

int sceMpegRingbufferPut(void *ring, int packets, int available)
{
    const int at = (s_Ring.first + s_Ring.count) % s_Ring.capacity;
    int done;
    (void)ring;
    packets = packets < available ? packets : available;
    packets = packets < s_Ring.capacity - at ? packets : s_Ring.capacity - at;
    if (packets <= 0)
        return 0;
    done = s_Ring.read(s_Ring.packets + at * PACKET, packets, s_Ring.argument);
    if (done > 0)
        s_Ring.count += done;
    return done;
}

int sceMpegQueryMemSize(int mode)
{
    (void)mode;
    return WORK_SIZE;
}

int sceMpegCreate(void *mpeg, void *work, int size, void *ring, int width, int mode, int top)
{
    (void)mpeg;
    (void)work;
    (void)size;
    (void)ring;
    (void)width;
    (void)mode;
    (void)top;
    Clear(&s_Pictures);
    Clear(&s_Sound);
    s_PacketsLeft = 0;
    s_VideoCodec = VideoCodec_Open();
    return s_VideoCodec ? 0 : ERROR_NO_MEMORY;
}

int sceMpegDelete(void *mpeg)
{
    (void)mpeg;
    VideoCodec_Close(s_VideoCodec);
    Codec_Close(s_SoundCodec);
    s_VideoCodec = 0;
    s_SoundCodec = 0;
    Clear(&s_Pictures);
    Clear(&s_Sound);
    return 0;
}

int sceMpegQueryStreamOffset(void *mpeg, const uint8_t *header, int *offset)
{
    (void)mpeg;
    *offset = 0;
    if (memcmp(header, "PSMF", 4))
        return ERROR_BAD_VALUE;
    *offset = ReadBig(header + 8, 4);
    s_PacketsLeft = ReadBig(header + 12, 4) / PACKET;
    return 0;
}

int sceMpegQueryStreamSize(const uint8_t *header, int *size)
{
    *size = ReadBig(header + 12, 4);
    return 0;
}

// The two streams are told apart by the function that reads them, so these are only something to hold.
void *sceMpegRegistStream(void *mpeg, int kind, int number)
{
    (void)mpeg;
    (void)number;
    return kind ? &s_Sound : &s_Pictures;
}

int sceMpegUnRegistStream(void *mpeg, void *stream)
{
    (void)mpeg;
    (void)stream;
    return 0;
}

void *sceMpegMallocAvcEsBuf(void *mpeg)
{
    (void)mpeg;
    return &s_Pictures;
}

int sceMpegFreeAvcEsBuf(void *mpeg, void *buffer)
{
    (void)mpeg;
    (void)buffer;
    return 0;
}

int sceMpegInitAu(void *mpeg, void *buffer, AccessUnit *unit)
{
    (void)mpeg;
    (void)buffer;
    unit->timeHigh = NO_TIME;
    unit->time = NO_TIME;
    return 0;
}

int sceMpegQueryAtracEsSize(void *mpeg, int *unitSize, int *outSize)
{
    (void)mpeg;
    *unitSize = SOUND_UNIT;
    *outSize = SOUND_SAMPLES * 4;
    return 0;
}

int sceMpegGetAvcAu(void *mpeg, void *stream, AccessUnit *unit, int *attribute)
{
    (void)mpeg;
    (void)stream;
    if (attribute)
        *attribute = 1;
    return TakeUnit(&s_Pictures, FindPictureEnd, unit);
}

int sceMpegGetAtracAu(void *mpeg, void *stream, AccessUnit *unit, void *attribute)
{
    (void)mpeg;
    (void)stream;
    (void)attribute;
    return TakeUnit(&s_Sound, FindSoundEnd, unit);
}

int sceMpegAtracDecode(void *mpeg, AccessUnit *unit, int16_t (*out)[2], int isFirst)
{
    static const int rates[8] = {32000, 44100, 48000};
    static int16_t samples[CODEC_MAX_SAMPLES][2];
    const uint8_t *header = s_Sound.unit;
    // Ears hear steps of the square as even ones.
    const int volume = Settings_Get(SETTING_MOVIE_VOLUME);
    int i;
    (void)mpeg;
    (void)unit;
    memset(out, 0, SOUND_SAMPLES * 4);
    if (s_Sound.unitSize <= SOUND_HEADER || ReadBig(header, 2) != 0x0FD0)
        return ERROR_DECODE;
    if (isFirst) {
        Codec_Close(s_SoundCodec);
        s_SoundCodec = Codec_Open(CODEC_ATRAC3PLUS, header[2] >> 2 & 7, rates[header[2] >> 5], s_Sound.unitSize - SOUND_HEADER,
            (const uint8_t *)"", 0);
    }
    if (s_SoundCodec && Codec_Decode(s_SoundCodec, header + SOUND_HEADER, samples) == SOUND_SAMPLES) {
        for (i = 0; i < SOUND_SAMPLES; i++) {
            out[i][0] = samples[i][0] * volume * volume / 100;
            out[i][1] = samples[i][1] * volume * volume / 100;
        }
    }
    return 0;
}

int sceMpegAvcDecodeMode(void *mpeg, const int *mode)
{
    (void)mpeg;
    s_PixelFormat = mode[1];
    if (s_PixelFormat != FORMAT_8888)
        Kernel_Log("movies in pixel format %d are not written", s_PixelFormat);
    return 0;
}

int sceMpegAvcQueryYCbCrSize(void *mpeg, int mode, int width, int height, int *size)
{
    (void)mpeg;
    (void)mode;
    *size = width * height * 3 / 2 + PICTURE_EXTRA;
    return 0;
}

int sceMpegAvcInitYCbCr(void *mpeg, int mode, int width, int height, uint8_t *buffer)
{
    (void)mpeg;
    (void)mode;
    memset(buffer, 0, width * height);
    memset(buffer + width * height, 0x80, width * height / 2);
    return 0;
}

// Keeps the picture in the game's buffer: brightness, then the two colour planes, without gaps.
static int Decode(const uint8_t *data, int size, uint8_t *out)
{
    int plane, row;
    if (!VideoCodec_Decode(s_VideoCodec, data, size, &s_Last))
        return 0;
    for (plane = 0; plane < 3; plane++) {
        const int width = plane ? s_Last.width / 2 : s_Last.width;
        const int height = plane ? s_Last.height / 2 : s_Last.height;
        for (row = 0; row < height; row++, out += width)
            memcpy(out, s_Last.planes[plane] + row * s_Last.strides[plane], width);
    }
    return 1;
}

int sceMpegAvcDecodeYCbCr(void *mpeg, AccessUnit *unit, const uint32_t *buffer, int *isShown)
{
    (void)mpeg;
    (void)unit;
    *isShown = Decode(s_Pictures.unit, s_Pictures.unitSize, Address_Get(*buffer));
    return 0;
}

int sceMpegAvcDecodeStopYCbCr(void *mpeg, const uint32_t *buffer, int *isShown)
{
    (void)mpeg;
    *isShown = Decode(0, 0, Address_Get(*buffer));
    return 0;
}

int sceMpegAvcDecodeFlush(void *mpeg)
{
    (void)mpeg;
    VideoCodec_Reset(s_VideoCodec);
    return 0;
}

typedef struct PictureDetail {
    int result;
    int recovery;
    int width, height;
    int crop[4];
    int others[4];
} PictureDetail;

int sceMpegAvcDecodeDetail(void *mpeg, PictureDetail *detail)
{
    (void)mpeg;
    memset(detail, 0, sizeof(*detail));
    detail->width = s_Last.width;
    detail->height = s_Last.height;
    return 0;
}

static uint32_t ToByte(int value)
{
    value = (value + 128) >> 8;
    return value < 0 ? 0 : value > 255 ? 255 : value;
}

typedef struct PictureArea {
    int x, y, width, height;
} PictureArea;

typedef struct ColourRule {
    int black, light;
    int blueToBlue, blueToGreen, redToGreen, redToRed;
} ColourRule;

// Television colours (BT.601): brightness from 16 to 235 as in the original movies, or from 0 to 255 as in the English ones.
static const ColourRule s_ColourRules[2] = {{16, 298, 516, 100, 208, 409}, {0, 256, 454, 88, 183, 359}};

int sceMpegAvcCsc(void *mpeg, const uint8_t *from, const PictureArea *area, int stride, uint32_t *to)
{
    const ColourRule *rule = &s_ColourRules[s_Last.isFullRange != 0];
    const int width = s_Last.width;
    const uint8_t *blues = from + width * s_Last.height;
    const uint8_t *reds = blues + width * s_Last.height / 4;
    int x, y;
    (void)mpeg;
    if (area->x < 0 || area->y < 0 || area->x + area->width > width || area->y + area->height > s_Last.height)
        return ERROR_BAD_VALUE;
    for (y = 0; y < area->height; y++) {
        const uint8_t *row = from + (area->y + y) * width;
        const int half = (area->y + y) / 2 * (width / 2);
        for (x = 0; x < area->width; x++) {
            const int light = (row[area->x + x] - rule->black) * rule->light;
            const int blue = blues[half + (area->x + x) / 2] - 128;
            const int red = reds[half + (area->x + x) / 2] - 128;
            to[y * stride + x] = 0xFF000000 | ToByte(light + rule->blueToBlue * blue) << 16 |
                                 ToByte(light - rule->blueToGreen * blue - rule->redToGreen * red) << 8 |
                                 ToByte(light + rule->redToRed * red);
        }
    }
    return 0;
}
