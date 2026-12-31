#include "game_texture.h"

#include <stdlib.h>
#include <string.h>

#define HEAD 16
#define IMAGE_HEAD 32
#define PALETTE_HEAD 16
#define MAP_HEAD 20
#define LARGEST 1024
#define BLOCK_WIDTH 16
#define BLOCK_HEIGHT 8
#define NO_TILE 0xFFFF
#define FLAG_TILED 1

typedef enum Format { FORMAT_565, FORMAT_5551, FORMAT_4444, FORMAT_8888, FORMAT_INDEX4, FORMAT_INDEX8, FORMAT_COUNT } Format;

// A file with one picture and up to one table of colours. Offsets are from its start.
typedef struct Layout {
    int format, isSwizzled, width, height, rowWidth, dataSize;
    int isTiled;
    int data;
    int paletteFormat, colorCount, palette, colors, colorSize;
    // Tiles across and down, and their size in points
    int map, across, down, tile;
} Layout;

static int Read16(const uint8_t *p)
{
    return p[0] | p[1] << 8;
}

static int Read32(const uint8_t *p)
{
    return (int)((uint32_t)Read16(p) | (uint32_t)Read16(p + 2) << 16);
}

static void Write16(uint8_t *p, int value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

static void Write32(uint8_t *p, int value)
{
    Write16(p, value);
    Write16(p + 2, value >> 16);
}

static int GetBits(int format)
{
    static const uint8_t bits[FORMAT_COUNT] = {16, 16, 16, 32, 4, 8};
    return bits[format];
}

static int ReadLayout(const uint8_t *file, int size, Layout *layout)
{
    const uint8_t *image = file + HEAD;
    int end;
    memset(layout, 0, sizeof(*layout));
    if (size < HEAD + IMAGE_HEAD || Read32(file) != 1 || (Read32(file + 4) != 0 && Read32(file + 4) != 1))
        return 0;
    layout->format = Read16(image);
    layout->isSwizzled = Read16(image + 2) != 0;
    layout->width = Read16(image + 4);
    layout->height = Read16(image + 6);
    layout->rowWidth = Read16(image + 8);
    layout->dataSize = Read32(image + 12);
    layout->isTiled = Read32(image + 20) & FLAG_TILED;
    layout->data = HEAD + IMAGE_HEAD;
    if (layout->format >= FORMAT_COUNT || !layout->width || !layout->height || layout->width > LARGEST || layout->height > LARGEST ||
        layout->rowWidth > LARGEST || layout->dataSize < 0 || (!layout->dataSize && !layout->isTiled) || layout->dataSize > size - layout->data)
        return 0;
    end = layout->data + layout->dataSize;
    if (Read32(file + 4)) {
        if (end + PALETTE_HEAD > size)
            return 0;
        layout->palette = end;
        layout->paletteFormat = Read16(file + end);
        layout->colorCount = Read16(file + end + 2);
        layout->colorSize = Read32(file + end + 4);
        layout->colors = end + PALETTE_HEAD;
        if (layout->paletteFormat > FORMAT_8888 || layout->colorCount > 256 || layout->colorSize < 0 ||
            layout->colorSize > size - layout->colors || layout->colorCount * GetBits(layout->paletteFormat) / 8 > layout->colorSize)
            return 0;
        end = layout->colors + layout->colorSize;
    }
    if (layout->format >= FORMAT_INDEX4 && !layout->colorCount)
        return 0;
    if (!layout->isTiled)
        return layout->rowWidth * layout->height * GetBits(layout->format) / 8 <= layout->dataSize;
    if (end + MAP_HEAD > size)
        return 0;
    layout->across = Read32(file + end);
    layout->down = Read32(file + end + 4);
    layout->tile = Read16(file + end + 10);
    layout->map = end + MAP_HEAD;
    return layout->tile >= 8 && layout->tile <= 512 && layout->across > 0 && layout->across <= LARGEST && layout->down > 0 &&
           layout->down <= LARGEST && layout->across * layout->down * 2 <= size - layout->map &&
           layout->across * layout->tile >= layout->width && layout->down * layout->tile >= layout->height;
}

static int Widen(int value, int bits)
{
    value <<= 8 - bits;
    return value | value >> bits | (bits == 4 ? 0 : value >> (2 * bits));
}

static uint32_t Combine(int r, int g, int b, int a)
{
    return (uint32_t)r | (uint32_t)g << 8 | (uint32_t)b << 16 | (uint32_t)a << 24;
}

static uint32_t ReadColor(const uint8_t *p, int format)
{
    const int value = Read16(p);
    switch (format) {
    case FORMAT_565:
        return Combine(Widen(value & 31, 5), Widen(value >> 5 & 63, 6), Widen(value >> 11, 5), 255);
    case FORMAT_5551:
        return Combine(Widen(value & 31, 5), Widen(value >> 5 & 31, 5), Widen(value >> 10 & 31, 5), value >> 15 ? 255 : 0);
    case FORMAT_4444:
        return Combine(Widen(value & 15, 4), Widen(value >> 4 & 15, 4), Widen(value >> 8 & 15, 4), Widen(value >> 12, 4));
    default:
        return Combine(p[0], p[1], p[2], p[3]);
    }
}

static int Narrow(uint32_t color, int shift, int bits)
{
    return ((int)(color >> shift & 255) * ((1 << bits) - 1) + 127) / 255;
}

static void WriteColor(uint8_t *p, int format, uint32_t color)
{
    switch (format) {
    case FORMAT_565:
        Write16(p, Narrow(color, 0, 5) | Narrow(color, 8, 6) << 5 | Narrow(color, 16, 5) << 11);
        break;
    case FORMAT_5551:
        Write16(p, Narrow(color, 0, 5) | Narrow(color, 8, 5) << 5 | Narrow(color, 16, 5) << 10 | (color >> 31) << 15);
        break;
    case FORMAT_4444:
        Write16(p, Narrow(color, 0, 4) | Narrow(color, 8, 4) << 4 | Narrow(color, 16, 4) << 8 | Narrow(color, 24, 4) << 12);
        break;
    default:
        Write32(p, (int)color);
        break;
    }
}

// The game makes this pure green transparent when it loads a table.
static int IsKey(const uint8_t *p, int format)
{
    switch (format) {
    case FORMAT_565:
        return Read16(p) == 0x07E0;
    case FORMAT_5551:
        return Read16(p) == 0x83E0;
    case FORMAT_4444:
        return Read16(p) == 0xF0F0;
    default:
        return p[0] == 0 && p[1] == 255 && p[2] == 0;
    }
}

// Where a point lies in a picture of this width, in half bytes. Swizzled pictures are stored in blocks.
static int FindPoint(int x, int y, int rowWidth, int bits, int isSwizzled)
{
    const int rowBytes = rowWidth * bits / 8;
    const int column = x * bits / 4;
    if (!isSwizzled)
        return y * rowBytes * 2 + column;
    return (y / BLOCK_HEIGHT * (rowBytes / BLOCK_WIDTH) + column / (BLOCK_WIDTH * 2)) * BLOCK_WIDTH * BLOCK_HEIGHT * 2 +
           y % BLOCK_HEIGHT * BLOCK_WIDTH * 2 + column % (BLOCK_WIDTH * 2);
}

static uint32_t GetValue(const uint8_t *data, int size, int place, int format)
{
    const int at = place / 2;
    if (at + GetBits(format) / 8 > size || at >= size)
        return 0;
    if (format == FORMAT_INDEX4)
        return place & 1 ? data[at] >> 4 : data[at] & 15;
    return format == FORMAT_INDEX8 ? data[at] : ReadColor(data + at, format);
}

int GameTexture_ReadSize(const uint8_t *file, int size, int *width, int *height)
{
    Layout layout;
    if (!ReadLayout(file, size, &layout))
        return 0;
    *width = layout.width;
    *height = layout.height;
    return 1;
}

static void ReadColors(const uint8_t *file, const Layout *layout, uint32_t *colors)
{
    int i;
    memset(colors, 0, 256 * sizeof(*colors));
    for (i = 0; i < layout->colorCount; i++) {
        const uint8_t *color = file + layout->colors + i * GetBits(layout->paletteFormat) / 8;
        colors[i] = IsKey(color, layout->paletteFormat) ? 0 : ReadColor(color, layout->paletteFormat);
    }
}

// Returns 0 where the map has no tile.
static int ReadPoint(const uint8_t *file, const Layout *layout, int x, int y, uint32_t *value)
{
    const int bits = GetBits(layout->format);
    int place;
    if (layout->isTiled) {
        const int tile = Read16(file + layout->map + (y / layout->tile * layout->across + x / layout->tile) * 2);
        *value = 0;
        if (tile == NO_TILE)
            return 0;
        place = tile * layout->tile * layout->tile * bits / 4 +
                FindPoint(x % layout->tile, y % layout->tile, layout->tile, bits, layout->isSwizzled);
    } else {
        place = FindPoint(x, y, layout->rowWidth, bits, layout->isSwizzled);
    }
    *value = GetValue(file + layout->data, layout->dataSize, place, layout->format);
    return 1;
}

int GameTexture_Decode(const uint8_t *file, int size, uint32_t *pixels)
{
    uint32_t colors[256], value;
    Layout layout;
    int x, y;
    if (!ReadLayout(file, size, &layout))
        return 0;
    ReadColors(file, &layout, colors);
    for (y = 0; y < layout.height; y++) {
        for (x = 0; x < layout.width; x++) {
            const int isThere = ReadPoint(file, &layout, x, y, &value);
            pixels[y * layout.width + x] = !isThere ? 0 : layout.format >= FORMAT_INDEX4 ? colors[value] : value;
        }
    }
    return 1;
}

// Reducing the colours: the box with the widest spread of colours is cut in two until there are enough.

typedef struct Shade {
    uint32_t color;
    int count;
} Shade;

static int s_Shift;

static int CompareShades(const void *a, const void *b)
{
    const uint32_t x = ((const Shade *)a)->color;
    const uint32_t y = ((const Shade *)b)->color;
    const int byShift = (int)(x >> s_Shift & 255) - (int)(y >> s_Shift & 255);
    return byShift ? byShift : (x > y) - (x < y);
}

static int CompareColors(const void *a, const void *b)
{
    const uint32_t x = *(const uint32_t *)a;
    const uint32_t y = *(const uint32_t *)b;
    return (x > y) - (x < y);
}

static int FindSpread(const Shade *shades, int count, int *shift)
{
    int widest = -1, channel, i;
    for (channel = 0; channel < 4; channel++) {
        int low = 255, high = 0;
        for (i = 0; i < count; i++) {
            const int value = (int)(shades[i].color >> (channel * 8) & 255);
            low = value < low ? value : low;
            high = value > high ? value : high;
        }
        if (high - low > widest) {
            widest = high - low;
            *shift = channel * 8;
        }
    }
    return widest;
}

static uint32_t GetAverage(const Shade *shades, int count)
{
    int64_t sums[4] = {0}, all = 0;
    int i, channel;
    for (i = 0; i < count; i++) {
        for (channel = 0; channel < 4; channel++)
            sums[channel] += (int64_t)(shades[i].color >> (channel * 8) & 255) * shades[i].count;
        all += shades[i].count;
    }
    return Combine((int)((sums[0] + all / 2) / all), (int)((sums[1] + all / 2) / all), (int)((sums[2] + all / 2) / all),
        (int)((sums[3] + all / 2) / all));
}

// Returns how many colours were needed, at most `room`, or -1 without memory.
static int ChooseColors(const uint32_t *pixels, int count, uint32_t *colors, int room)
{
    int starts[257] = {0}, spreads[256], shifts[256];
    uint32_t *sorted = malloc((size_t)count * sizeof(*sorted));
    Shade *shades = malloc((size_t)count * sizeof(*shades));
    int found = 0, boxes = 1, i;
    if (!sorted || !shades) {
        free(sorted);
        free(shades);
        return -1;
    }
    memcpy(sorted, pixels, (size_t)count * sizeof(*sorted));
    qsort(sorted, (size_t)count, sizeof(*sorted), CompareColors);
    for (i = 0; i < count; i++) {
        if (!found || shades[found - 1].color != sorted[i]) {
            shades[found].color = sorted[i];
            shades[found++].count = 0;
        }
        shades[found - 1].count++;
    }
    free(sorted);
    starts[1] = found;
    spreads[0] = found > 1 ? FindSpread(shades, found, &shifts[0]) : 0;
    while (boxes < room) {
        int widest = 0, start, length, half, middle;
        int64_t all = 0, before = 0;
        for (i = 1; i < boxes; i++)
            widest = spreads[i] > spreads[widest] ? i : widest;
        if (!spreads[widest])
            break;
        start = starts[widest];
        length = starts[widest + 1] - start;
        s_Shift = shifts[widest];
        qsort(shades + start, (size_t)length, sizeof(*shades), CompareShades);
        for (i = 0; i < length; i++)
            all += shades[start + i].count;
        for (half = 0; half < length - 1 && before * 2 < all; half++)
            before += shades[start + half].count;
        middle = start + (half ? half : 1);
        for (i = boxes; i > widest; i--) {
            starts[i + 1] = starts[i];
            spreads[i] = spreads[i - 1];
            shifts[i] = shifts[i - 1];
        }
        starts[widest + 1] = middle;
        boxes++;
        for (i = widest; i < widest + 2; i++)
            spreads[i] = starts[i + 1] - starts[i] > 1 ? FindSpread(shades + starts[i], starts[i + 1] - starts[i], &shifts[i]) : 0;
    }
    for (i = 0; i < boxes; i++)
        colors[i] = GetAverage(shades + starts[i], starts[i + 1] - starts[i]);
    free(shades);
    return boxes;
}

static int FindNearest(const uint32_t *colors, int count, uint32_t color)
{
    int best = 0, i;
    int64_t smallest = INT64_MAX;
    for (i = 0; i < count && smallest; i++) {
        const int alpha = (int)(color >> 24) + 1;
        int64_t distance = 0;
        int shift;
        for (shift = 0; shift < 32; shift += 8) {
            const int64_t difference = (int)(color >> shift & 255) - (int)(colors[i] >> shift & 255);
            // The colour of a point nobody sees hardly matters.
            distance += difference * difference * (shift == 24 ? 1024 : alpha * 4 + 1);
        }
        if (distance < smallest) {
            smallest = distance;
            best = i;
        }
    }
    return best;
}

static void PutValue(uint8_t *data, int place, int format, uint32_t value)
{
    uint8_t *at = data + place / 2;
    if (format == FORMAT_INDEX4)
        *at = (uint8_t)(place & 1 ? (*at & 15) | value << 4 : (*at & 0xF0) | value);
    else if (format == FORMAT_INDEX8)
        *at = (uint8_t)value;
    else
        WriteColor(at, format, value);
}

// The points of a texture as they are stored. A tiled one goes on behind the edges of the picture, up to the end of its tiles.
typedef struct Points {
    int width, height;
    uint32_t *values;
    // Whether the original has nothing there
    uint8_t *isMissing;
} Points;

static int ReadPoints(const uint8_t *file, const Layout *layout, Points *points)
{
    int x, y;
    points->width = layout->isTiled ? layout->across * layout->tile : layout->width;
    points->height = layout->isTiled ? layout->down * layout->tile : layout->height;
    points->values = malloc((size_t)points->width * points->height * sizeof(*points->values));
    points->isMissing = malloc((size_t)points->width * points->height);
    if (!points->values || !points->isMissing)
        return 0;
    for (y = 0; y < points->height; y++) {
        for (x = 0; x < points->width; x++) {
            const int at = y * points->width + x;
            points->isMissing[at] = (uint8_t)!ReadPoint(file, layout, x, y, &points->values[at]);
        }
    }
    return 1;
}

// Whether a tile has to be stored: the original has it, or something was painted where it had none.
static int IsTileSeen(const uint8_t *file, const Layout *layout, const uint32_t *pixels, int index)
{
    const int left = index % layout->across * layout->tile;
    const int top = index / layout->across * layout->tile;
    int x, y;
    if (Read16(file + layout->map + index * 2) != NO_TILE)
        return 1;
    for (y = top; y < top + layout->tile && y < layout->height; y++) {
        for (x = left; x < left + layout->tile && x < layout->width; x++) {
            if (pixels[y * layout->width + x] >> 24)
                return 1;
        }
    }
    return 0;
}

static int FindColor(const uint32_t *colors, int count, uint32_t color)
{
    int i = 0;
    while (i < count && colors[i] != color)
        i++;
    return i < count ? i : -1;
}

// Some textures are drawn with other tables than their own, so everything that did not change keeps its number, and new colours take
// numbers nobody uses. Returns 0 when there are too many of them.
static int FitColors(const uint8_t *file, const Layout *layout, const uint32_t *pixels, Points *points, uint32_t *colors, int room)
{
    uint8_t isUsed[256] = {0};
    int x, y, i;
    for (i = 0; i < points->width * points->height; i++)
        points->isMissing[i] |= i % points->width < layout->width && i / points->width < layout->height &&
                                pixels[i / points->width * layout->width + i % points->width] != colors[points->values[i]];
    for (i = 0; i < points->width * points->height; i++)
        isUsed[points->values[i]] |= !points->isMissing[i];
    for (y = 0; y < layout->height; y++) {
        for (x = 0; x < layout->width; x++) {
            const int at = y * points->width + x;
            const uint32_t color = pixels[y * layout->width + x];
            if (!points->isMissing[at] ||
                (layout->isTiled && !IsTileSeen(file, layout, pixels, y / layout->tile * layout->across + x / layout->tile)))
                continue;
            i = FindColor(colors, room, color);
            if (i < 0) {
                for (i = 0; i < room && isUsed[i]; i++) {
                }
                if (i == room)
                    return 0;
                colors[i] = color;
            }
            isUsed[i] = 1;
            points->values[at] = (uint32_t)i;
        }
    }
    return 1;
}

// All colours are chosen anew. Smooth drawing mixes in the colours of points nobody sees, but here they only cost places.
static int ReplaceColors(const Layout *layout, const uint32_t *pixels, Points *points, uint32_t *colors, int room)
{
    const int count = layout->width * layout->height;
    uint32_t *seen = malloc((size_t)count * sizeof(*seen));
    int used, i;
    if (!seen)
        return 0;
    for (i = 0; i < count; i++)
        seen[i] = pixels[i] >> 24 ? pixels[i] : 0;
    memset(colors, 0, 256 * sizeof(*colors));
    used = ChooseColors(seen, count, colors, room);
    memset(points->isMissing, 1, (size_t)points->width * points->height);
    for (i = 0; i < count && used > 0; i++) {
        uint32_t *value = &points->values[i / layout->width * points->width + i % layout->width];
        *value = i % layout->width && seen[i] == seen[i - 1] ? value[-1] : (uint32_t)FindNearest(colors, used, seen[i]);
    }
    free(seen);
    return used > 0;
}

// New points behind the edges go on with the last ones of the picture, because smooth drawing mixes them in.
static void ExtendEdges(const Layout *layout, Points *points)
{
    int x, y;
    for (y = 0; y < points->height; y++) {
        for (x = 0; x < points->width; x++) {
            const int at = y * points->width + x;
            const int fromX = x < layout->width ? x : layout->width - 1;
            const int fromY = y < layout->height ? y : layout->height - 1;
            if (points->isMissing[at] && (x >= layout->width || y >= layout->height))
                points->values[at] = points->values[fromY * points->width + fromX];
        }
    }
}

static void MakeTile(const Layout *layout, const Points *points, int index, uint8_t *to)
{
    const int bits = GetBits(layout->format);
    const int left = index % layout->across * layout->tile;
    const int top = index / layout->across * layout->tile;
    int x, y;
    memset(to, 0, (size_t)(layout->tile * layout->tile * bits / 8));
    for (y = 0; y < layout->tile; y++) {
        for (x = 0; x < layout->tile; x++)
            PutValue(to, FindPoint(x, y, layout->tile, bits, layout->isSwizzled), layout->format,
                points->values[(top + y) * points->width + left + x]);
    }
}

static uint8_t *EncodeTiles(const uint8_t *original, const Layout *layout, const uint32_t *pixels, const Points *points, int *newSize)
{
    const int tileBytes = layout->tile * layout->tile * GetBits(layout->format) / 8;
    const int places = layout->across * layout->down;
    const int most = places * tileBytes;
    const int tail = (layout->palette ? PALETTE_HEAD + layout->colorSize : 0) + MAP_HEAD + places * 2;
    uint8_t *out = calloc(1, (size_t)(layout->data + most + tail + 16));
    uint8_t *tiles = out ? out + layout->data : 0;
    uint8_t *map = out ? malloc((size_t)places * 2) : 0;
    // The game sets aside room for the corners of the tiles it draws, so it has to know how many these are.
    int count = 0, drawn = 0, i, at;
    if (!map) {
        free(out);
        return 0;
    }
    for (i = 0; i < places; i++) {
        uint8_t *tile = tiles + count * tileBytes;
        int same = 0;
        if (!IsTileSeen(original, layout, pixels, i)) {
            Write16(map + i * 2, NO_TILE);
            continue;
        }
        MakeTile(layout, points, i, tile);
        while (same < count && memcmp(tiles + same * tileBytes, tile, (size_t)tileBytes))
            same++;
        count += same == count;
        drawn++;
        Write16(map + i * 2, same);
    }
    // A texture without anything in it still needs a tile for the graphics chip.
    count += !count;
    memcpy(out, original, (size_t)layout->data);
    Write32(out + HEAD + 12, count * tileBytes);
    at = layout->data + count * tileBytes;
    memset(out + at, 0, (size_t)(most + tail - count * tileBytes));
    if (layout->palette) {
        memcpy(out + at, original + layout->palette, (size_t)(PALETTE_HEAD + layout->colorSize));
        at += PALETTE_HEAD + layout->colorSize;
    }
    memcpy(out + at, original + layout->map - MAP_HEAD, MAP_HEAD);
    Write16(out + at + 8, drawn);
    Write32(out + at + 12, count);
    memcpy(out + at + MAP_HEAD, map, (size_t)places * 2);
    free(map);
    *newSize = (at + MAP_HEAD + places * 2 + 15) & ~15;
    return out;
}

uint8_t *GameTexture_Encode(const uint8_t *original, int size, const uint32_t *pixels, int *newSize)
{
    uint32_t colors[256], before[256];
    Points points = {0};
    Layout layout;
    uint8_t *out = 0;
    int isFine, i, x, y;
    if (!ReadLayout(original, size, &layout))
        return 0;
    isFine = ReadPoints(original, &layout, &points);
    ReadColors(original, &layout, colors);
    memcpy(before, colors, sizeof(before));
    if (isFine && layout.format >= FORMAT_INDEX4) {
        const int room = layout.format == FORMAT_INDEX4 && layout.colorCount > 16 ? 16 : layout.colorCount;
        isFine = FitColors(original, &layout, pixels, &points, colors, room) || ReplaceColors(&layout, pixels, &points, colors, room);
    } else if (isFine) {
        for (i = 0; i < layout.width * layout.height; i++)
            points.values[i / layout.width * points.width + i % layout.width] = pixels[i];
    }
    if (isFine && layout.isTiled) {
        ExtendEdges(&layout, &points);
        out = EncodeTiles(original, &layout, pixels, &points, newSize);
    } else if (isFine && (out = malloc((size_t)size)) != 0) {
        memcpy(out, original, (size_t)size);
        *newSize = size;
        for (y = 0; y < layout.height; y++)
            for (x = 0; x < layout.width; x++)
                PutValue(out + layout.data, FindPoint(x, y, layout.rowWidth, GetBits(layout.format), layout.isSwizzled), layout.format,
                    points.values[y * layout.width + x]);
    }
    for (i = 0; out && i < layout.colorCount; i++) {
        uint8_t *color = out + layout.data + Read32(out + HEAD + 12) + PALETTE_HEAD + i * GetBits(layout.paletteFormat) / 8;
        if (colors[i] == before[i])
            continue;
        WriteColor(color, layout.paletteFormat, colors[i]);
        // One step less green, so that the game does not take it for the transparent one
        if (IsKey(color, layout.paletteFormat))
            WriteColor(color, layout.paletteFormat, colors[i] - (layout.paletteFormat == FORMAT_8888 ? 0x100 : 0x1200));
    }
    free(points.values);
    free(points.isMissing);
    return out;
}
