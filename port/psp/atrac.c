// ATRAC3 music and voices. Reads the length and loop from the file, so everything that waits for a sound works.
// The sound itself is not decoded yet: the game gets silence, and is told that all data is already loaded.
#include "kernel.h"

#include <string.h>

#define MAX_SOUNDS 6
#define ERROR_BAD_ID ((int)0x80630005)
#define ERROR_UNKNOWN_FORMAT ((int)0x80630006)
#define ERROR_ALL_DECODED ((int)0x80630024)
#define ALL_DATA_LOADED (-1)
#define FORMAT_ATRAC3 0x270
#define FRAME_ATRAC3 1024
#define FRAME_ATRAC3PLUS 2048
#define BYTES_PER_SAMPLE 4

typedef struct Sound {
    int used;
    int frame;
    int length;
    int position;
    int loops;
} Sound;

static Sound s_Sounds[MAX_SOUNDS];

static unsigned int GetWord(const unsigned char *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24;
}

static Sound *GetSound(int id)
{
    return id >= 0 && id < MAX_SOUNDS && s_Sounds[id].used ? &s_Sounds[id] : 0;
}

static int ReadHeader(Sound *sound, const unsigned char *data, unsigned int size)
{
    unsigned int at = 12;
    if (size < at || memcmp(data, "RIFF", 4) || memcmp(data + 8, "WAVE", 4))
        return 0;
    while (at + 12 <= size && memcmp(data + at, "data", 4)) {
        if (!memcmp(data + at, "fmt ", 4))
            sound->frame = (data[at + 8] | data[at + 9] << 8) == FORMAT_ATRAC3 ? FRAME_ATRAC3 : FRAME_ATRAC3PLUS;
        else if (!memcmp(data + at, "fact", 4))
            sound->length = (int)GetWord(data + at + 8);
        at += 8 + ((GetWord(data + at + 4) + 1) & ~1u);
    }
    return sound->frame && sound->length > 0;
}

int sceAtracSetDataAndGetID(const void *data, unsigned int size)
{
    Sound sound = {0};
    int id;
    for (id = 0; id < MAX_SOUNDS && s_Sounds[id].used; id++) {
    }
    if (id == MAX_SOUNDS || !ReadHeader(&sound, data, size))
        return ERROR_UNKNOWN_FORMAT;
    sound.used = 1;
    s_Sounds[id] = sound;
    return id;
}

int sceAtracReleaseAtracID(int id)
{
    Sound *sound = GetSound(id);
    if (!sound)
        return ERROR_BAD_ID;
    sound->used = 0;
    return 0;
}

int sceAtracDecodeData(int id, void *out, int *samples, int *isEnd, int *remaining)
{
    Sound *sound = GetSound(id);
    int count;
    *samples = 0;
    *isEnd = 1;
    *remaining = ALL_DATA_LOADED;
    if (!sound)
        return ERROR_BAD_ID;
    count = sound->length - sound->position;
    if (count <= 0)
        return ERROR_ALL_DECODED;
    if (count > sound->frame)
        count = sound->frame;
    memset(out, 0, count * BYTES_PER_SAMPLE);
    sound->position += count;
    // A negative number of loops means forever.
    if (sound->position >= sound->length && sound->loops) {
        sound->position = 0;
        if (sound->loops > 0)
            sound->loops--;
    }
    *samples = count;
    *isEnd = sound->position >= sound->length;
    return 0;
}

int sceAtracGetRemainFrame(int id, int *remaining)
{
    (void)id;
    *remaining = ALL_DATA_LOADED;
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
    *status = 1;
    return 0;
}

int sceAtracGetStreamDataInfo(int id, void **to, unsigned int *size, unsigned int *offset)
{
    (void)id;
    *to = 0;
    *size = 0;
    *offset = 0;
    return 0;
}

int sceAtracAddStreamData(int id, unsigned int size)
{
    (void)id;
    (void)size;
    return 0;
}

// Two areas of address, writable bytes, least bytes and file offset. Nothing has to be loaded again.
int sceAtracGetBufferInfoForResetting(int id, unsigned int sample, unsigned int areas[8])
{
    (void)id;
    (void)sample;
    memset(areas, 0, 8 * sizeof(areas[0]));
    return 0;
}

int sceAtracResetPlayPosition(int id, unsigned int sample, unsigned int first, unsigned int second)
{
    Sound *sound = GetSound(id);
    (void)first;
    (void)second;
    if (!sound)
        return ERROR_BAD_ID;
    sound->position = (int)sample < sound->length ? (int)sample : 0;
    return 0;
}

int sceAtracGetInternalErrorInfo(int id, int *error)
{
    (void)id;
    *error = 0;
    return 0;
}
