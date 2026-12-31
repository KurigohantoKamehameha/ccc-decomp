#include "png.h"

#include "deflate.h"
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

static void Write32(uint8_t *p, uint32_t value)
{
    p[0] = (uint8_t)(value >> 24);
    p[1] = (uint8_t)(value >> 16);
    p[2] = (uint8_t)(value >> 8);
    p[3] = (uint8_t)value;
}

// The contents are already in their place behind the length and the kind. Returns where the next chunk starts.
static uint8_t *EndChunk(uint8_t *chunk, uint32_t kind, int size)
{
    Write32(chunk, (uint32_t)size);
    Write32(chunk + 4, kind);
    Write32(chunk + 8 + size, Deflate_Checksum(0, chunk + 4, size + 4));
    return chunk + 12 + size;
}

// Returns how many colours there are, or 257 for more than fit into a table.
static int FindColors(const uint32_t *pixels, int count, uint32_t *colors, uint8_t *indices)
{
    int found = 0, i, k;
    for (i = 0; i < count; i++) {
        if (i && pixels[i] == pixels[i - 1]) {
            indices[i] = indices[i - 1];
            continue;
        }
        for (k = 0; k < found && colors[k] != pixels[i]; k++) {
        }
        if (k == 256)
            return 257;
        if (k == found)
            colors[found++] = pixels[i];
        indices[i] = (uint8_t)k;
    }
    return found;
}

uint8_t *Png_Encode(const uint32_t *pixels, int width, int height, int *size)
{
    static const uint8_t mark[8] = {137, 'P', 'N', 'G', 13, 10, 26, 10};
    uint32_t colors[256], sum = 1, high = 0;
    const int count = width * height;
    uint8_t *indices = malloc((size_t)count);
    const int found = indices ? FindColors(pixels, count, colors, indices) : 257;
    const int channels = found <= 256 ? 1 : 4;
    const int rowBytes = width * channels + 1;
    uint8_t *rows = malloc((size_t)rowBytes * height);
    uint8_t *file = malloc((size_t)Deflate_GetRoom(rowBytes * height) + 2048);
    uint8_t *to = file;
    int x, y, packed = -1;
    if (rows && file && indices) {
        for (y = 0; y < height; y++) {
            uint8_t *row = rows + y * rowBytes;
            *row++ = 0;
            for (x = 0; x < width && channels == 1; x++)
                row[x] = indices[y * width + x];
            for (x = 0; x < width && channels == 4; x++) {
                const uint32_t color = pixels[y * width + x];
                row[x * 4] = (uint8_t)color;
                row[x * 4 + 1] = (uint8_t)(color >> 8);
                row[x * 4 + 2] = (uint8_t)(color >> 16);
                row[x * 4 + 3] = (uint8_t)(color >> 24);
            }
        }
        memcpy(to, mark, sizeof(mark));
        to += sizeof(mark);
        Write32(to + 8, (uint32_t)width);
        Write32(to + 12, (uint32_t)height);
        to[16] = 8;
        to[17] = channels == 1 ? COLOR_PALETTE : COLOR_RGB_ALPHA;
        to[18] = to[19] = to[20] = 0;
        to = EndChunk(to, KIND('I', 'H', 'D', 'R'), 13);
        if (channels == 1) {
            for (x = 0; x < found; x++) {
                to[8 + x * 3] = (uint8_t)colors[x];
                to[9 + x * 3] = (uint8_t)(colors[x] >> 8);
                to[10 + x * 3] = (uint8_t)(colors[x] >> 16);
            }
            to = EndChunk(to, KIND('P', 'L', 'T', 'E'), found * 3);
            for (x = 0; x < found; x++)
                to[8 + x] = (uint8_t)(colors[x] >> 24);
            to = EndChunk(to, KIND('t', 'R', 'N', 'S'), found);
        }
        to[8] = 0x78;
        to[9] = 0x01;
        packed = Deflate(rows, rowBytes * height, to + 10);
    }
    if (packed >= 0) {
        for (x = 0; x < rowBytes * height; x++) {
            sum = (sum + rows[x]) % 65521;
            high = (high + sum) % 65521;
        }
        Write32(to + 10 + packed, high << 16 | sum);
        to = EndChunk(to, KIND('I', 'D', 'A', 'T'), packed + 6);
        to = EndChunk(to, KIND('I', 'E', 'N', 'D'), 0);
        *size = (int)(to - file);
    } else {
        free(file);
        file = 0;
    }
    free(rows);
    free(indices);
    return file;
}
