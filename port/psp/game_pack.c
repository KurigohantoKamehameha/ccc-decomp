#include "game_pack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HAS_NAMES 0x80000000u
#define MOST_FILES 0xFFFF
#define COMPRESSED_MARK "IECP"
#define COMPRESSED_HEAD 8
#define WINDOW 4096
#define WINDOW_START 0xFEE
#define SHORTEST 3
#define LONGEST 18
#define LARGEST_PACK (64 << 20)

static uint32_t Read32(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static void Write32(uint8_t *p, uint32_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
}

static int Round16(int size)
{
    return (size + 15) & ~15;
}

int GamePack_Open(GamePack *pack, const uint8_t *data, int size)
{
    const uint32_t count = size >= 4 ? Read32(data) & ~HAS_NAMES : 0;
    int64_t end = Round16((int)(count & MOST_FILES) * 4 + 4);
    uint32_t i;
    if (!count || count > MOST_FILES || !(Read32(data) & HAS_NAMES) || end > size)
        return 0;
    pack->data = data;
    pack->count = (int)count;
    pack->index = 0;
    pack->at = (int)end;
    for (i = 0; i < count; i++)
        end += GAME_PACK_NAME + (int64_t)Read32(data + 4 + i * 4);
    return end <= size;
}

void GamePack_Next(GamePack *pack, GamePackFile *file)
{
    memcpy(file->name, pack->data + pack->at, GAME_PACK_NAME);
    file->name[GAME_PACK_NAME] = 0;
    file->data = pack->data + pack->at + GAME_PACK_NAME;
    file->size = (int)Read32(pack->data + 4 + pack->index * 4);
    pack->at += GAME_PACK_NAME + file->size;
    pack->index++;
}

uint8_t *GamePack_Make(const GamePackFile *files, int count, int *size)
{
    int at = Round16(count * 4 + 4);
    uint8_t *data;
    int i;
    *size = at;
    for (i = 0; i < count; i++)
        *size += GAME_PACK_NAME + Round16(files[i].size);
    data = calloc(1, (size_t)*size);
    if (!data)
        return 0;
    Write32(data, (uint32_t)count | HAS_NAMES);
    for (i = 0; i < count; i++) {
        Write32(data + 4 + i * 4, (uint32_t)Round16(files[i].size));
        memcpy(data + at, files[i].name, GAME_PACK_NAME);
        memcpy(data + at + GAME_PACK_NAME, files[i].data, (size_t)files[i].size);
        at += GAME_PACK_NAME + Round16(files[i].size);
    }
    return data;
}

// Some packs are compressed: single bytes, and copies of 3 to 18 bytes from the last 4096. Eight of them share a byte that says which
// is which. A copy names its place in a window that starts at WINDOW_START and holds zeros at first.

int GamePack_IsCompressed(const uint8_t *data, int size)
{
    return size > COMPRESSED_HEAD && !memcmp(data, COMPRESSED_MARK, 4);
}

uint8_t *GamePack_Decompress(const uint8_t *data, int size, int *plainSize)
{
    const uint32_t length = Read32(data + 4);
    uint8_t *out = length <= LARGEST_PACK ? calloc(1, length + 1) : 0;
    uint32_t to = 0;
    int at = COMPRESSED_HEAD;
    int flags = 0;
    if (!out)
        return 0;
    while (at < size && to < length) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            flags = data[at++] | 0xFF00;
            if (at >= size)
                break;
        }
        if (flags & 1) {
            out[to++] = data[at++];
        } else if (at + 1 < size) {
            const int place = data[at] | (data[at + 1] & 0xF0) << 4;
            int count = (data[at + 1] & 15) + SHORTEST;
            const uint32_t back = (to + WINDOW_START - place) & (WINDOW - 1);
            for (; count && to < length; count--, to++)
                out[to] = to >= (back ? back : WINDOW) ? out[to - (back ? back : WINDOW)] : 0;
            at += 2;
        } else {
            break;
        }
    }
    *plainSize = (int)length;
    return out;
}

uint8_t *GamePack_Compress(const uint8_t *data, int size, int *packedSize)
{
    uint8_t *out = malloc((size_t)size + size / 8 + COMPRESSED_HEAD + 2);
    // Where three bytes with this sum were last, plus one
    int *last = calloc(WINDOW, sizeof(*last));
    int at = 0, to = COMPRESSED_HEAD, flagsAt = 0, used = 8;
    if (!out || !last) {
        free(out);
        free(last);
        return 0;
    }
    memcpy(out, COMPRESSED_MARK, 4);
    Write32(out + 4, size);
    while (at < size) {
        int length = 0, from = 0, end;
        if (used == 8) {
            used = 0;
            flagsAt = to++;
            out[flagsAt] = 0;
        }
        if (at + SHORTEST <= size) {
            int *place = &last[(data[at] ^ data[at + 1] << 3 ^ data[at + 2] << 6) & (WINDOW - 1)];
            from = *place - 1;
            if (from >= 0 && at - from < WINDOW)
                while (length < LONGEST && at + length < size && data[from + length] == data[at + length])
                    length++;
        }
        if (length >= SHORTEST) {
            const int place = (from + WINDOW_START) & (WINDOW - 1);
            out[to++] = (uint8_t)place;
            out[to++] = (uint8_t)((place >> 4 & 0xF0) | (length - SHORTEST));
        } else {
            length = 1;
            out[flagsAt] |= 1 << used;
            out[to++] = data[at];
        }
        used++;
        for (end = at + length; at < end; at++)
            if (at + SHORTEST <= size)
                last[(data[at] ^ data[at + 1] << 3 ^ data[at + 2] << 6) & (WINDOW - 1)] = at + 1;
    }
    free(last);
    *packedSize = to;
    return out;
}

void GamePack_GetPictureName(char *out, size_t size, const char *name)
{
    const char *dot = strrchr(name, '.');
    const int length = (int)(dot && !strchr(dot, '/') ? dot - name : (ptrdiff_t)strlen(name));
    snprintf(out, size, "%.*s.png", length, name);
}
