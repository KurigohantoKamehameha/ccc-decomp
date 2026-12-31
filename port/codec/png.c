#include "png.h"

#include "inflate.h"

#include <stdlib.h>
#include <string.h>

#define FIRST_CHUNK 8
#define HEADER_END 33
#define LARGEST 16384
#define KIND(a, b, c, d) ((uint32_t)(a) << 24 | (b) << 16 | (c) << 8 | (d))

typedef enum ColorKind { COLOR_GRAY = 0, COLOR_RGB = 2, COLOR_PALETTE = 3, COLOR_GRAY_ALPHA = 4, COLOR_RGB_ALPHA = 6 } ColorKind;

typedef struct Header {
    int width, height;
    int depth;
    int kind;
    int channels;
} Header;

typedef struct Colors {
    uint8_t palette[256][4];
    // The one colour that is transparent in a picture without alpha
    int clear[3];
    int hasClear;
} Colors;

static uint32_t Read32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
}

static int ReadHeader(const uint8_t *file, int size, Header *header)
{
    static const uint8_t mark[8] = {137, 'P', 'N', 'G', 13, 10, 26, 10};
    static const uint8_t channels[7] = {1, 0, 3, 1, 2, 0, 4};
    int depth;
    if (size < HEADER_END || memcmp(file, mark, sizeof(mark)) || Read32(file + 12) != KIND('I', 'H', 'D', 'R'))
        return 0;
    if (Read32(file + 16) - 1 >= LARGEST || Read32(file + 20) - 1 >= LARGEST)
        return 0;
    header->width = (int)Read32(file + 16);
    header->height = (int)Read32(file + 20);
    header->depth = depth = file[24];
    header->kind = file[25];
    if (file[25] > 6 || !channels[file[25]] || file[26] || file[27] || file[28])
        return 0;
    header->channels = channels[file[25]];
    if (depth < 8)
        return (header->kind == COLOR_PALETTE || header->kind == COLOR_GRAY) && (depth == 1 || depth == 2 || depth == 4);
    return depth == 8 || (depth == 16 && header->kind != COLOR_PALETTE);
}

int Png_ReadSize(const uint8_t *file, int size, int *width, int *height)
{
    Header header;
    if (!ReadHeader(file, size, &header))
        return 0;
    *width = header.width;
    *height = header.height;
    return 1;
}

static void ReadClear(const Header *header, const uint8_t *data, uint32_t size, Colors *colors)
{
    uint32_t i;
    if (header->kind == COLOR_PALETTE) {
        for (i = 0; i < size && i < 256; i++)
            colors->palette[i][3] = data[i];
    } else if (header->channels < 4 && header->channels != 2 && size >= (uint32_t)header->channels * 2) {
        for (i = 0; i < (uint32_t)header->channels; i++)
            colors->clear[i] = data[i * 2] << 8 | data[i * 2 + 1];
        colors->hasClear = 1;
    }
}

// The packed points can be spread over several chunks. Returns them in one piece, without the two bytes in front.
static uint8_t *ReadChunks(const uint8_t *file, int size, const Header *header, Colors *colors, int *packedSize)
{
    uint8_t *packed = malloc(size);
    int at = FIRST_CHUNK;
    int count = 0;
    uint32_t i;
    while (packed && size - at >= 12) {
        const uint32_t length = Read32(file + at);
        const uint32_t kind = Read32(file + at + 4);
        const uint8_t *data = file + at + 8;
        if (length > (uint32_t)(size - at - 12) || kind == KIND('I', 'E', 'N', 'D'))
            break;
        if (kind == KIND('P', 'L', 'T', 'E')) {
            for (i = 0; i < length / 3 && i < 256; i++)
                memcpy(colors->palette[i], data + i * 3, 3);
        } else if (kind == KIND('t', 'R', 'N', 'S')) {
            ReadClear(header, data, length, colors);
        } else if (kind == KIND('I', 'D', 'A', 'T')) {
            memcpy(packed + count, data, length);
            count += (int)length;
        }
        at += (int)length + 12;
    }
    if (packed && count > 2) {
        *packedSize = count - 2;
        return packed;
    }
    free(packed);
    return 0;
}

static int Guess(int left, int up, int corner)
{
    const int byLeft = abs(up - corner);
    const int byUp = abs(left - corner);
    const int byCorner = abs(left + up - 2 * corner);
    return byLeft <= byUp && byLeft <= byCorner ? left : byUp <= byCorner ? up : corner;
}

// Every byte was stored as the difference to its neighbours.
static int UndoFilter(int filter, uint8_t *line, const uint8_t *above, int length, int step)
{
    int i;
    if (filter > 4)
        return 0;
    for (i = 0; i < length && filter; i++) {
        const int left = i >= step ? line[i - step] : 0;
        const int corner = i >= step ? above[i - step] : 0;
        const int up = above[i];
        line[i] += (uint8_t)(filter == 1 ? left : filter == 2 ? up : filter == 3 ? (left + up) / 2 : Guess(left, up, corner));
    }
    return 1;
}

static int ReadValue(const uint8_t *line, int index, int depth)
{
    if (depth == 16)
        return line[index * 2] << 8 | line[index * 2 + 1];
    if (depth == 8)
        return line[index];
    return line[index * depth / 8] >> (8 - depth - index * depth % 8) & ((1 << depth) - 1);
}

static void ReadLine(const Header *header, const Colors *colors, const uint8_t *line, uint8_t *out)
{
    const int channels = header->channels;
    const int most = (1 << header->depth) - 1;
    int x, i;
    for (x = 0; x < header->width; x++, out += 4) {
        int values[4];
        int isClear = colors->hasClear;
        for (i = 0; i < channels; i++) {
            values[i] = ReadValue(line, x * channels + i, header->depth);
            isClear &= i > 2 || values[i] == colors->clear[i];
        }
        if (header->kind == COLOR_PALETTE) {
            memcpy(out, colors->palette[values[0]], 4);
            continue;
        }
        for (i = 0; i < 3; i++)
            out[i] = (uint8_t)(values[channels > 2 ? i : 0] * 255 / most);
        out[3] = channels == 2 || channels == 4 ? (uint8_t)(values[channels - 1] * 255 / most) : isClear ? 0 : 255;
    }
}

int Png_Decode(const uint8_t *file, int size, uint32_t *pixels, int count)
{
    Header header;
    Colors colors;
    uint8_t *packed, *lines;
    const uint8_t *above;
    int packedSize, length, step, y;
    int isGood = 0;
    if (!ReadHeader(file, size, &header) || header.width * header.height != count)
        return 0;
    memset(&colors, 0, sizeof(colors));
    for (y = 0; y < 256; y++)
        colors.palette[y][3] = 255;
    length = (header.width * header.channels * header.depth + 7) / 8;
    step = (header.channels * header.depth + 7) / 8;
    packed = ReadChunks(file, size, &header, &colors, &packedSize);
    // One empty line above the first
    lines = packed ? calloc(header.height + 1, length + 1) : 0;
    if (lines && Inflate(packed + 2, packedSize, lines + length + 1, header.height * (length + 1)) == header.height * (length + 1)) {
        above = lines + 1;
        isGood = 1;
        for (y = 0; y < header.height && isGood; y++) {
            uint8_t *line = lines + (size_t)(y + 1) * (length + 1);
            isGood = UndoFilter(line[0], line + 1, above, length, step);
            ReadLine(&header, &colors, line + 1, (uint8_t *)(pixels + (size_t)y * header.width));
            above = line + 1;
        }
    }
    free(lines);
    free(packed);
    return isGood;
}
