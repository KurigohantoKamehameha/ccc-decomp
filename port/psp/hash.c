#include "hash.h"

#define P32_1 0x9E3779B1u
#define P32_2 0x85EBCA77u
#define P32_3 0xC2B2AE3Du
#define P32_4 0x27D4EB2Fu
#define P32_5 0x165667B1u
#define P64_1 0x9E3779B185EBCA87ull
#define P64_2 0xC2B2AE3D27D4EB4Full
#define P64_3 0x165667B19E3779F9ull
#define P64_4 0x85EBCA77C2B2AE63ull
#define P64_5 0x27D4EB2F165667C5ull

static uint32_t Turn32(uint32_t value, int bits)
{
    return value << bits | value >> (32 - bits);
}

static uint64_t Turn64(uint64_t value, int bits)
{
    return value << bits | value >> (64 - bits);
}

static uint32_t Read32(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static uint64_t Read64(const uint8_t *p)
{
    return Read32(p) | (uint64_t)Read32(p + 4) << 32;
}

static uint32_t Round32(uint32_t lane, uint32_t value)
{
    return Turn32(lane + value * P32_2, 13) * P32_1;
}

static uint64_t Round64(uint64_t lane, uint64_t value)
{
    return Turn64(lane + value * P64_2, 31) * P64_1;
}

uint32_t Hash_Make32(const void *data, size_t size, uint32_t seed)
{
    const uint8_t *p = data;
    const uint8_t *end = p + size;
    uint32_t hash = seed + P32_5;
    int i;
    if (size >= 16) {
        uint32_t lanes[4] = {seed + P32_1 + P32_2, seed + P32_2, seed, seed - P32_1};
        for (; end - p >= 16; p += 16) {
            for (i = 0; i < 4; i++)
                lanes[i] = Round32(lanes[i], Read32(p + i * 4));
        }
        hash = Turn32(lanes[0], 1) + Turn32(lanes[1], 7) + Turn32(lanes[2], 12) + Turn32(lanes[3], 18);
    }
    hash += (uint32_t)size;
    for (; end - p >= 4; p += 4)
        hash = Turn32(hash + Read32(p) * P32_3, 17) * P32_4;
    for (; p < end; p++)
        hash = Turn32(hash + *p * P32_5, 11) * P32_1;
    hash = (hash ^ hash >> 15) * P32_2;
    hash = (hash ^ hash >> 13) * P32_3;
    return hash ^ hash >> 16;
}

uint64_t Hash_Make64(const void *data, size_t size, uint64_t seed)
{
    const uint8_t *p = data;
    const uint8_t *end = p + size;
    uint64_t hash = seed + P64_5;
    int i;
    if (size >= 32) {
        uint64_t lanes[4] = {seed + P64_1 + P64_2, seed + P64_2, seed, seed - P64_1};
        for (; end - p >= 32; p += 32) {
            for (i = 0; i < 4; i++)
                lanes[i] = Round64(lanes[i], Read64(p + i * 8));
        }
        hash = Turn64(lanes[0], 1) + Turn64(lanes[1], 7) + Turn64(lanes[2], 12) + Turn64(lanes[3], 18);
        for (i = 0; i < 4; i++)
            hash = (hash ^ Round64(0, lanes[i])) * P64_1 + P64_4;
    }
    hash += size;
    for (; end - p >= 8; p += 8)
        hash = Turn64(hash ^ Round64(0, Read64(p)), 27) * P64_1 + P64_4;
    if (end - p >= 4) {
        hash = Turn64(hash ^ Read32(p) * P64_1, 23) * P64_2 + P64_3;
        p += 4;
    }
    for (; p < end; p++)
        hash = Turn64(hash ^ *p * P64_5, 11) * P64_1;
    hash = (hash ^ hash >> 33) * P64_2;
    hash = (hash ^ hash >> 29) * P64_3;
    return hash ^ hash >> 32;
}
