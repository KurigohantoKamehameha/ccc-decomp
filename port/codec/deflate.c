#include "deflate.h"

#include <stdlib.h>
#include <string.h>

#define WINDOW 32768
#define HASH_SIZE 32768
#define SHORTEST 3
#define LONGEST 258
#define MOST_TRIES 32
#define END_OF_BLOCK 256
#define FIRST_LENGTH 257

typedef struct Output {
    uint8_t *to;
    uint32_t bits;
    int count;
} Output;

static void PutBits(Output *output, uint32_t value, int count)
{
    output->bits |= value << output->count;
    output->count += count;
    while (output->count >= 8) {
        *output->to++ = (uint8_t)output->bits;
        output->bits >>= 8;
        output->count -= 8;
    }
}

// Codes are written from their highest bit on, all other numbers from the lowest.
static void PutCode(Output *output, uint32_t code, int count)
{
    uint32_t turned = 0;
    int i;
    for (i = 0; i < count; i++)
        turned |= (code >> i & 1) << (count - 1 - i);
    PutBits(output, turned, count);
}

static void PutSymbol(Output *output, int symbol)
{
    if (symbol < 144)
        PutCode(output, 0x30 + symbol, 8);
    else if (symbol < 256)
        PutCode(output, 0x190 + symbol - 144, 9);
    else if (symbol < 280)
        PutCode(output, symbol - 256, 7);
    else
        PutCode(output, 0xC0 + symbol - 280, 8);
}

// Lengths and distances fall into groups that get wider, `perWidth` of each width.
static int FindGroup(int value, int perWidth, int *extra, int *rest)
{
    int group = 0, start = 0;
    *extra = 0;
    while (value >= start + (1 << *extra)) {
        start += 1 << *extra;
        group++;
        *extra = group < perWidth * 2 ? 0 : group / perWidth - 1;
    }
    *rest = value - start;
    return group;
}

static void PutCopy(Output *output, int length, int distance)
{
    int extra, rest, group;
    if (length == LONGEST) {
        PutSymbol(output, 285);
    } else {
        group = FindGroup(length - SHORTEST, 4, &extra, &rest);
        PutSymbol(output, FIRST_LENGTH + group);
        PutBits(output, (uint32_t)rest, extra);
    }
    group = FindGroup(distance - 1, 2, &extra, &rest);
    PutCode(output, (uint32_t)group, 5);
    PutBits(output, (uint32_t)rest, extra);
}

static uint32_t GetHash(const uint8_t *p)
{
    return ((uint32_t)(p[0] | p[1] << 8 | p[2] << 16) * 0x9E3779B1u) >> 17;
}

int Deflate_GetRoom(int size)
{
    return size + size / 8 + 16;
}

int Deflate(const uint8_t *data, int size, uint8_t *out)
{
    Output output = {out, 0, 0};
    // Where each hash was last, and for every place in the window the one before with the same hash; all plus one
    int *last = calloc(HASH_SIZE + WINDOW, sizeof(*last));
    int *before = last + HASH_SIZE;
    int at = 0;
    if (!last)
        return -1;
    PutBits(&output, 3, 3);
    while (at < size) {
        int best = 0, from = 0, end;
        if (at + SHORTEST <= size) {
            const int most = size - at < LONGEST ? size - at : LONGEST;
            int place = last[GetHash(data + at)] - 1;
            int tries;
            for (tries = 0; tries < MOST_TRIES && place >= 0 && at - place <= WINDOW && best < most; tries++) {
                if (data[place + best] == data[at + best]) {
                    int length = 0;
                    while (length < most && data[place + length] == data[at + length])
                        length++;
                    if (length > best) {
                        best = length;
                        from = place;
                    }
                }
                place = before[place % WINDOW] - 1;
            }
        }
        if (best < SHORTEST) {
            best = 1;
            PutSymbol(&output, data[at]);
        } else {
            PutCopy(&output, best, at - from);
        }
        for (end = at + best; at < end; at++) {
            if (at + SHORTEST <= size) {
                const uint32_t hash = GetHash(data + at);
                before[at % WINDOW] = last[hash];
                last[hash] = at + 1;
            }
        }
    }
    PutSymbol(&output, END_OF_BLOCK);
    PutBits(&output, 0, 7);
    free(last);
    return (int)(output.to - out);
}

uint32_t Deflate_Checksum(uint32_t sum, const uint8_t *data, int size)
{
    static const uint32_t table[16] = {0x00000000, 0x1DB71064, 0x3B6E20C8, 0x26D930AC, 0x76DC4190, 0x6B6B51F4, 0x4DB26158, 0x5005713C,
        0xEDB88320, 0xF00F9344, 0xD6D6A3E8, 0xCB61B38C, 0x9B64C2B0, 0x86D3D2D4, 0xA00AE278, 0xBDBDF21C};
    int i;
    sum = ~sum;
    for (i = 0; i < size; i++) {
        sum = table[(sum ^ data[i]) & 15] ^ sum >> 4;
        sum = table[(sum ^ data[i] >> 4) & 15] ^ sum >> 4;
    }
    return ~sum;
}
