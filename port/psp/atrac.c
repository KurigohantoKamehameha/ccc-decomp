// ATRAC3 music and voices. The original decoder plays from a small ring of memory that the game keeps filling. Here the file
// grows in memory as the game loads it, so loops and jumps need no reloading. Mods can use WAV files instead.
#include "../platform/platform.h"
#include "../codec/codec.h"
#include "kernel.h"

#include <stdlib.h>
#include <string.h>

#define MAX_SOUNDS 6
#define ERROR_NO_FREE_ID ((int)0x80630003)
#define ERROR_BAD_ID ((int)0x80630005)
#define ERROR_UNKNOWN_FORMAT ((int)0x80630006)
#define ERROR_NOT_LOADED ((int)0x80630023)
#define ERROR_ALL_DECODED ((int)0x80630024)
#define ALL_DATA_LOADED (-1)
#define FORMAT_ATRAC3 0x270
#define FORMAT_PCM 1
#define FORMAT_EXTENDED 0xFFFE
#define FORMAT_FIELDS 18
#define LEAST_FORMAT_FIELDS 16
#define LOAD_SIZE 0x8000
#define LOAD_SIZE_PCM 0x40000
#define OUTPUT_RATE 44100
#define BLOCK_SAMPLES_PCM 1024
// Samples a decoder puts out before the first one of the file.
#define DELAY_ATRAC3 69
#define DELAY_ATRAC3PLUS 368
// A block needs the ones before it to sound right.
#define BLOCKS_BEFORE 2
// How many samples around it are read for one of another rate
#define SAMPLES_AROUND 3

typedef struct Sound {
    uint8_t *file;
    unsigned int loaded;
    unsigned int size;
    unsigned int dataStart;
    // For a WAV file: of one sample
    int blockSize;
    int blockSamples;
    // Of a WAV file, or 0
    int rate;
    int channels;
    int length;
    // Where the first audible sample lies in what the decoder puts out.
    int start;
    int position;
    int hasLoop;
    int loopStart;
    int loopEnd;
    int loops;
    Codec *codec;
    int decodedBlock;
    int16_t decoded[CODEC_MAX_SAMPLES][2];
} Sound;

static Sound *s_Sounds[MAX_SOUNDS];

static unsigned int GetWord(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24;
}

static int GetHalf(const uint8_t *p)
{
    return p[0] | p[1] << 8;
}

static int Min(int a, int b)
{
    return a < b ? a : b;
}

static int Max(int a, int b)
{
    return a > b ? a : b;
}

static Sound *GetSound(int id)
{
    return id >= 0 && id < MAX_SOUNDS ? s_Sounds[id] : 0;
}

static void ReadFormat(Sound *sound, const uint8_t *format, unsigned int size)
{
    const int kind = GetHalf(format);
    const int isOld = kind == FORMAT_ATRAC3;
    const int rate = (int)GetWord(format + 4);
    if (kind == FORMAT_PCM || (kind == FORMAT_EXTENDED && size >= 26 && GetHalf(format + 24) == FORMAT_PCM)) {
        const int channels = GetHalf(format + 2);
        if (GetHalf(format + 14) != 16 || channels < 1 || channels > 2 || rate < 8000 || rate > 192000) {
            Kernel_Log("a WAV file needs 16 bits, one or two channels and 8000 to 192000 Hz");
            return;
        }
        sound->rate = rate;
        sound->channels = channels;
        sound->blockSize = channels * 2;
        sound->blockSamples = BLOCK_SAMPLES_PCM;
        return;
    }
    if (size < FORMAT_FIELDS)
        return;
    sound->blockSize = GetHalf(format + 12);
    sound->blockSamples = isOld ? 1024 : 2048;
    sound->codec = Codec_Open(isOld ? CODEC_ATRAC3 : CODEC_ATRAC3PLUS, GetHalf(format + 2), (int)GetWord(format + 4),
        sound->blockSize, format + FORMAT_FIELDS, (int)size - FORMAT_FIELDS);
    sound->start = isOld ? DELAY_ATRAC3 : DELAY_ATRAC3PLUS;
}

static int ReadHeader(Sound *sound, const uint8_t *data, unsigned int size)
{
    unsigned int at = 12;
    int firstSample = 0;
    if (size < at || memcmp(data, "RIFF", 4) || memcmp(data + 8, "WAVE", 4))
        return 0;
    while (at + 8 <= size) {
        const uint8_t *chunk = data + at + 8;
        unsigned int chunkSize = GetWord(data + at + 4);
        if (!memcmp(data + at, "data", 4)) {
            sound->dataStart = at + 8;
            sound->size = sound->dataStart + chunkSize;
            if (sound->rate)
                sound->length = (int)((int64_t)(chunkSize / sound->blockSize) * OUTPUT_RATE / sound->rate);
            break;
        }
        if (chunkSize > size - at - 8)
            return 0;
        if (!memcmp(data + at, "fmt ", 4) && chunkSize >= LEAST_FORMAT_FIELDS && !sound->blockSize) {
            ReadFormat(sound, chunk, chunkSize);
        } else if (!memcmp(data + at, "fact", 4) && chunkSize >= 8) {
            sound->length = (int)GetWord(chunk);
            sound->start += (int)GetWord(chunk + 4);
            firstSample = (int)GetWord(chunk + (chunkSize >= 12 ? 8 : 4));
        } else if (!memcmp(data + at, "smpl", 4) && chunkSize >= 52 && GetWord(chunk + 28)) {
            sound->hasLoop = 1;
            sound->loopStart = (int)GetWord(chunk + 44);
            sound->loopEnd = (int)GetWord(chunk + 48) + 1;
        }
        at += 8 + ((chunkSize + 1) & ~1u);
    }
    sound->loopStart -= firstSample;
    sound->loopEnd -= firstSample;
    if (sound->rate) {
        sound->loopStart = (int)((int64_t)sound->loopStart * OUTPUT_RATE / sound->rate);
        sound->loopEnd = (int)((int64_t)sound->loopEnd * OUTPUT_RATE / sound->rate);
    }
    if (!sound->hasLoop || sound->loopStart < 0 || sound->loopEnd > sound->length || sound->loopStart >= sound->loopEnd) {
        sound->loopStart = 0;
        sound->loopEnd = sound->length;
    }
    return sound->dataStart && sound->blockSize && sound->length > 0;
}

static void FreeSound(Sound *sound)
{
    Codec_Close(sound->codec);
    Platform_DeleteLowMemory(sound->file, sound->size + CODEC_PADDING);
    free(sound);
}

int sceAtracSetDataAndGetID(const void *data, unsigned int size)
{
    Sound *sound;
    int id;
    for (id = 0; id < MAX_SOUNDS && s_Sounds[id]; id++) {
    }
    if (id == MAX_SOUNDS)
        return ERROR_NO_FREE_ID;
    sound = calloc(1, sizeof(*sound));
    if (!ReadHeader(sound, data, size)) {
        FreeSound(sound);
        return ERROR_UNKNOWN_FORMAT;
    }
    sound->loaded = size < sound->size ? size : sound->size;
    sound->file = Platform_NewLowMemory(sound->size + CODEC_PADDING);
    if (!sound->file) {
        Kernel_Log("no memory for a piece of music");
        FreeSound(sound);
        return ERROR_NO_FREE_ID;
    }
    memcpy(sound->file, data, sound->loaded);
    sound->decodedBlock = -1;
    s_Sounds[id] = sound;
    return id;
}

int sceAtracReleaseAtracID(int id)
{
    Sound *sound = GetSound(id);
    if (!sound)
        return ERROR_BAD_ID;
    FreeSound(sound);
    s_Sounds[id] = 0;
    return 0;
}

static int CountLoadedBlocks(const Sound *sound)
{
    const int blocks = (int)((sound->loaded - sound->dataStart) / sound->blockSize);
    if (!sound->rate)
        return blocks;
    // Blocks of a WAV file count samples at the port's rate. The last one may be shorter and needs its neighbours.
    if (sound->loaded >= sound->size)
        return sound->length / sound->blockSamples + 1;
    return Max((int)((int64_t)(blocks - SAMPLES_AROUND) * OUTPUT_RATE / sound->rate) / sound->blockSamples, 0);
}

// How much of the file is needed up to the end of a block
static unsigned int GetEnd(const Sound *sound, int block)
{
    if (!sound->rate)
        return sound->dataStart + (unsigned int)(block + 1) * sound->blockSize;
    return sound->dataStart +
        (unsigned int)((int64_t)(block + 2) * sound->blockSamples * sound->rate / OUTPUT_RATE + SAMPLES_AROUND) * sound->blockSize;
}

static int ReadSample(const Sound *sound, int sample, int channel)
{
    const int count = (int)((sound->size - sound->dataStart) / sound->blockSize);
    const int at = Max(Min(sample, count - 1), 0);
    return (int16_t)GetHalf(sound->file + sound->dataStart + at * sound->blockSize + (channel < sound->channels ? channel : 0) * 2);
}

// Other rates are read between the samples, along a curve through the four nearest ones.
static void ReadBlock(Sound *sound, int block)
{
    int i, channel;
    for (i = 0; i < sound->blockSamples; i++) {
        const int64_t place = ((int64_t)block * sound->blockSamples + i) * sound->rate;
        const int first = (int)(place / OUTPUT_RATE);
        const float part = (float)(place % OUTPUT_RATE) / OUTPUT_RATE;
        for (channel = 0; channel < 2; channel++) {
            const float a = (float)ReadSample(sound, first - 1, channel);
            const float b = (float)ReadSample(sound, first, channel);
            const float c = (float)ReadSample(sound, first + 1, channel);
            const float d = (float)ReadSample(sound, first + 2, channel);
            const float value = b + 0.5f * part * (c - a + part * (2 * a - 5 * b + 4 * c - d + part * (3 * (b - c) + d - a)));
            sound->decoded[i][channel] = (int16_t)(value > 32767 ? 32767 : value < -32768 ? -32768 : value);
        }
    }
}

static int CountRemaining(const Sound *sound)
{
    int rest;
    if (sound->loaded >= sound->size)
        return ALL_DATA_LOADED;
    rest = CountLoadedBlocks(sound) - (sound->position + sound->start) / sound->blockSamples;
    return rest > 0 ? rest : 0;
}

static void DecodeBlock(Sound *sound, int block)
{
    int at = sound->decodedBlock + 1;
    if (block == sound->decodedBlock)
        return;
    if (sound->rate) {
        ReadBlock(sound, block);
        sound->decodedBlock = block;
        return;
    }
    if (block != at)
        at = block > BLOCKS_BEFORE ? block - BLOCKS_BEFORE : 0;
    for (; at <= block; at++) {
        const uint8_t *from = sound->file + sound->dataStart + (unsigned int)at * sound->blockSize;
        if (!sound->codec || !Codec_Decode(sound->codec, from, sound->decoded))
            memset(sound->decoded, 0, sizeof(sound->decoded));
    }
    sound->decodedBlock = block;
}

int sceAtracDecodeData(int id, void *out, int *samples, int *isEnd, int *remaining)
{
    Sound *sound = GetSound(id);
    int raw, block, count, end;
    *samples = 0;
    *isEnd = 1;
    *remaining = 0;
    if (!sound)
        return ERROR_BAD_ID;
    if (sound->position >= sound->length)
        return ERROR_ALL_DECODED;
    raw = sound->position + sound->start;
    block = raw / sound->blockSamples;
    if (block >= CountLoadedBlocks(sound) && sound->loaded < sound->size) {
        *isEnd = 0;
        return ERROR_NOT_LOADED;
    }
    if (block < CountLoadedBlocks(sound))
        DecodeBlock(sound, block);
    else
        memset(sound->decoded, 0, sizeof(sound->decoded));
    end = sound->loops && sound->position < sound->loopEnd ? sound->loopEnd : sound->length;
    count = Min(sound->blockSamples - raw % sound->blockSamples, end - sound->position);
    memcpy(out, sound->decoded[raw % sound->blockSamples], count * sizeof(sound->decoded[0]));
    sound->position += count;
    // A negative number of loops means forever.
    if (sound->position >= end && sound->loops) {
        sound->position = sound->loopStart;
        if (sound->loops > 0)
            sound->loops--;
    }
    *samples = count;
    *isEnd = sound->position >= sound->length;
    *remaining = CountRemaining(sound);
    return 0;
}

int sceAtracGetRemainFrame(int id, int *remaining)
{
    Sound *sound = GetSound(id);
    if (!sound)
        return ERROR_BAD_ID;
    *remaining = CountRemaining(sound);
    return 0;
}

int sceAtracGetNextDecodePosition(int id, unsigned int *position)
{
    Sound *sound = GetSound(id);
    if (!sound)
        return ERROR_BAD_ID;
    *position = sound->position;
    return sound->position < sound->length ? 0 : ERROR_ALL_DECODED;
}

int sceAtracSetLoopNum(int id, int loops)
{
    Sound *sound = GetSound(id);
    if (!sound)
        return ERROR_BAD_ID;
    sound->loops = loops;
    return 0;
}

int sceAtracGetLoopStatus(int id, int *loops, unsigned int *status)
{
    Sound *sound = GetSound(id);
    if (!sound)
        return ERROR_BAD_ID;
    *loops = sound->loops;
    *status = sound->hasLoop;
    return 0;
}

// Where the next part of the file goes, how much of it and from where.
int sceAtracGetStreamDataInfo(int id, void **to, unsigned int *size, unsigned int *offset)
{
    Sound *sound = GetSound(id);
    *size = 0;
    if (!sound)
        return ERROR_BAD_ID;
    *to = sound->file + sound->loaded;
    *offset = sound->loaded;
    *size = Min(sound->rate ? LOAD_SIZE_PCM : LOAD_SIZE, (int)(sound->size - sound->loaded));
    return 0;
}

int sceAtracAddStreamData(int id, unsigned int size)
{
    Sound *sound = GetSound(id);
    if (!sound)
        return ERROR_BAD_ID;
    sound->loaded += Min((int)size, (int)(sound->size - sound->loaded));
    return 0;
}

// Two areas of address, writable bytes, least bytes and file offset; the second one is never needed.
int sceAtracGetBufferInfoForResetting(int id, unsigned int sample, unsigned int areas[8])
{
    Sound *sound = GetSound(id);
    unsigned int needed;
    memset(areas, 0, 8 * sizeof(areas[0]));
    if (!sound)
        return ERROR_BAD_ID;
    needed = GetEnd(sound, (int)(sample + sound->start) / sound->blockSamples) + LOAD_SIZE;
    if (needed > sound->size)
        needed = sound->size;
    areas[0] = Address_Of(sound->file + sound->loaded);
    areas[1] = areas[2] = needed > sound->loaded ? needed - sound->loaded : 0;
    areas[3] = sound->loaded;
    return 0;
}

int sceAtracResetPlayPosition(int id, unsigned int sample, unsigned int first, unsigned int second)
{
    Sound *sound = GetSound(id);
    (void)second;
    if (!sound)
        return ERROR_BAD_ID;
    sceAtracAddStreamData(id, first);
    sound->position = (int)sample < sound->length ? (int)sample : 0;
    return 0;
}

int sceAtracGetInternalErrorInfo(int id, int *error)
{
    (void)id;
    *error = 0;
    return 0;
}
