#include "symbols.h"

#include "../platform/platform.h"
#include "button_label.h"
#include "hash.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define SEED 0x53594D42
#define KEY_SIZE 128
#define NAME_SIZE 24
// Every so many pictures the names are asked for again, for a gamepad that was exchanged.
#define PATIENCE 16

typedef enum SymbolButton {
    SYMBOL_CIRCLE,
    SYMBOL_CROSS,
    SYMBOL_SQUARE,
    SYMBOL_TRIANGLE,
    SYMBOL_L,
    SYMBOL_R,
    SYMBOL_START,
    SYMBOL_SELECT,
    SYMBOL_COUNT
} SymbolButton;

// What is around and behind a button in the picture
typedef enum SymbolBehind {
    BEHIND_NOTHING,
    BEHIND_PICTURE,
    // A black disc that the new button takes the place of
    BEHIND_DISC
} SymbolBehind;

// A picture is known by the checksum of its first bytes, its size in bytes and the checksum of all of it. Large pictures of the game
// lie in memory as many small ones, so a button can reach beyond the edges.
struct SymbolPlace {
    uint32_t key;
    int size;
    uint32_t contents;
    int16_t x, y;
    uint8_t width, height;
    // How far the new button reaches beyond the old one
    uint8_t grow;
    uint8_t button;
    uint8_t behind;
    // The numbers of its colours in the palette
    uint8_t ink, back;
};

static const SymbolPlace s_Places[] = {
#include "symbol_places.h"
};

#define PLACE_COUNT (int)(sizeof(s_Places) / sizeof(s_Places[0]))

static char s_Names[SYMBOL_COUNT][NAME_SIZE];
static PlatformDevice s_Device;
static int s_Version = 1;

static const uint32_t s_Buttons[SYMBOL_COUNT] = {0x2000, 0x4000, 0x8000, 0x1000, 0x0100, 0x0200, 0x0008, 0x0001};

int Symbols_Update(void)
{
    static int wait;
    static int seen = -1;
    const int change = Platform_GetLabelChange();
    int i;
    if (change == seen && wait--)
        return s_Version;
    wait = PATIENCE;
    seen = change;
    for (i = 0; i < SYMBOL_COUNT; i++) {
        char name[NAME_SIZE] = "";
        const PlatformDevice device = Platform_GetButtonLabel(s_Buttons[i], name, sizeof(name));
        if (device != s_Device || strcmp(name, s_Names[i])) {
            s_Device = device;
            strcpy(s_Names[i], name);
            s_Version++;
        }
    }
    return s_Version;
}

const char *ButtonLabel_Get(uint32_t button, int *isGamepad)
{
    int i;
    *isGamepad = s_Device == PLATFORM_DEVICE_GAMEPAD;
    for (i = 0; i < SYMBOL_COUNT; i++) {
        if (s_Buttons[i] == button)
            return s_Names[i];
    }
    return "";
}

// Finding

static int IsSameTexture(const SymbolPlace *a, const SymbolPlace *b)
{
    return b < s_Places + PLACE_COUNT && a->key == b->key && a->size == b->size && a->contents == b->contents;
}

const SymbolPlace *Symbols_Find(const Level *level)
{
    const int room = level->stride * level->height;
    uint32_t key, contents = 0;
    int size = 0;
    int low = 0;
    int high = PLACE_COUNT;
    if (room < KEY_SIZE || Ge_Bits(GE_TEXTURE_FORMAT, 0, 4) < 4 || !Texture_UsesPalette())
        return 0;
    key = Hash_Make32(level->pixels, KEY_SIZE, SEED);
    while (low < high) {
        const int middle = (low + high) / 2;
        if (s_Places[middle].key < key)
            low = middle + 1;
        else
            high = middle;
    }
    for (; low < PLACE_COUNT && s_Places[low].key == key; low++) {
        if (s_Places[low].size > room)
            break;
        if (s_Places[low].size != size)
            contents = Hash_Make32(level->pixels, size = s_Places[low].size, SEED);
        if (s_Places[low].contents == contents)
            return &s_Places[low];
    }
    return 0;
}

// Drawing. Letters and signs are lines between points of a grid, each point two digits, with a comma before a new line. Letters are 4
// steps wide and 6 high, signs 8 by 8.

typedef struct Drawing {
    const char *name;
    const char *lines;
} Drawing;

static const Drawing s_Letters[] = {
    {"A", "06 01 10 30 41 46,03 43"},
    {"B", "00 30 41 42 33 44 45 36 06 00,03 33"},
    {"C", "41 30 10 01 05 16 36 45"},
    {"D", "00 30 41 45 36 06 00"},
    {"E", "40 00 06 46,03 33"},
    {"F", "40 00 06,03 33"},
    {"G", "41 30 10 01 05 16 36 45 43 23"},
    {"H", "00 06,40 46,03 43"},
    {"I", "10 30,20 26,16 36"},
    {"J", "40 45 36 16 05"},
    {"K", "00 06,40 03 46"},
    {"L", "00 06 46"},
    {"M", "06 00 23 40 46"},
    {"N", "06 00 46 40"},
    {"O", "10 30 41 45 36 16 05 01 10"},
    {"P", "06 00 30 41 42 33 03"},
    {"Q", "10 30 41 45 36 16 05 01 10,24 46"},
    {"R", "06 00 30 41 42 33 03,23 46"},
    {"S", "41 30 10 01 02 13 33 44 45 36 16 05"},
    {"T", "00 40,20 26"},
    {"U", "00 05 16 36 45 40"},
    {"V", "00 26 40"},
    {"W", "00 16 23 36 40"},
    {"X", "00 46,40 06"},
    {"Y", "00 23 40,23 26"},
    {"Z", "00 40 06 46"},
    {"0", "10 30 41 45 36 16 05 01 10,24 22"},
    {"1", "11 20 26,16 36"},
    {"2", "01 10 30 41 42 06 46"},
    {"3", "01 10 30 41 42 33 44 45 36 16 05,13 33"},
    {"4", "36 30 04 44"},
    {"5", "40 00 02 32 43 45 36 16 05"},
    {"6", "41 30 10 01 05 16 36 45 44 33 03"},
    {"7", "00 40 16"},
    {"8", "13 02 01 10 30 41 42 33 13 04 05 16 36 45 44 33"},
    {"9", "43 13 02 01 10 30 41 45 36 16 05"},
    {"-", "13 33"},
    {"+", "03 43,21 25"},
    {"=", "02 42,04 44"},
    {",", "25 16"},
    {".", "26 26"},
    {";", "22 22,25 16"},
    {":", "22 22,25 25"},
    {"/", "40 06"},
    {"\\", "00 46"},
    {"[", "30 10 16 36"},
    {"]", "10 30 36 16"},
    {"'", "20 22"},
    {"`", "10 21"},
    {"^", "02 20 42"},
    {"<", "40 03 46"},
    {">", "00 43 06"},
    {"@", "33 13 14 34 31 01 06 46"},
    {"#", "10 16,30 36,02 42,04 44"},
};

// The names are those of Platform_GetButtonLabel. A ring is the one sign without lines.
#define RING "ring"

static const Drawing s_Signs[] = {
    {"○", RING},
    {"×", "22 66,62 26"},
    {"□", "22 62 66 26 22"},
    {"△", "41 76 16 41"},
    {"Up", "47 41,23 41 63"},
    {"Down", "41 47,25 47 65"},
    {"Left", "74 14,32 14 36"},
    {"Right", "14 74,52 74 56"},
    {"Return", "72 75 15,33 15 37"},
    {"Keypad Enter", "72 75 15,33 15 37"},
    {"Space", "14 16 76 74"},
    {"Backspace", "14 32 72 76 36 14,43 65,63 45"},
    {"Tab", "14 64,42 64 46,72 76"},
    {"Left Shift", "41 74 54 57 37 34 14 41"},
    {"Right Shift", "41 74 54 57 37 34 14 41"},
    {"Left Click", "31 51 62 66 57 37 26 22 31,24 64,41 44,32 33"},
    {"Right Click", "31 51 62 66 57 37 26 22 31,24 64,41 44,52 53"},
};

static const Drawing s_ShortNames[] = {
    {"Escape", "Esc"},
    {"Left Ctrl", "Ctrl"},
    {"Right Ctrl", "Ctrl"},
    {"Left Alt", "Alt"},
    {"Right Alt", "Alt"},
    {"CapsLock", "Caps"},
    {"PageUp", "PgUp"},
    {"PageDown", "PgDn"},
    {"Delete", "Del"},
    {"Insert", "Ins"},
    {"Touchpad", "Pad"},
};

#define FIND(list, name) FindDrawing(list, (int)(sizeof(list) / sizeof(list[0])), name)
#define MAX_LINES 64
#define MOST_LETTERS 7
#define LETTER_WIDTH 4.0f
#define LETTER_GAP 1.8f
#define LETTER_HEIGHT 6.0f
#define SIGN_SIZE 8.0f
// The space around what is drawn, in points of the texture
#define BORDER 1.8f

typedef struct Line {
    float x, y, toX, toY;
} Line;

// A button, in points of the texture from its left upper corner
typedef struct Symbol {
    Line lines[MAX_LINES];
    int count;
    // Half the width of the lines
    float line;
    // The radius of a ring, or 0
    float ring;
    float left, width, height;
    // The radius of the corners
    float corner;
} Symbol;

static const char *FindDrawing(const Drawing *list, int count, const char *name)
{
    int i;
    for (i = 0; i < count; i++) {
        if (!strcmp(list[i].name, name))
            return list[i].lines;
    }
    return 0;
}

static void AddLines(Symbol *symbol, const char *lines, float x, float y, float stepX, float stepY)
{
    float lastX = 0, lastY = 0;
    int isNew = 1;
    for (; *lines; lines++) {
        float toX, toY;
        if (*lines == ',')
            isNew = 1;
        if (*lines == ',' || *lines == ' ')
            continue;
        toX = x + (lines[0] - '0') * stepX;
        toY = y + (lines[1] - '0') * stepY;
        lines++;
        if (!isNew && symbol->count < MAX_LINES) {
            Line *line = &symbol->lines[symbol->count++];
            line->x = lastX;
            line->y = lastY;
            line->toX = toX;
            line->toY = toY;
        }
        lastX = toX;
        lastY = toY;
        isNew = 0;
    }
}

static float Min(float a, float b)
{
    return a < b ? a : b;
}

static void WriteName(Symbol *symbol, const char *name)
{
    const int length = (int)strlen(name) < MOST_LETTERS ? (int)strlen(name) : MOST_LETTERS;
    const float steps = length * LETTER_WIDTH + (length - 1) * LETTER_GAP;
    const float stepY = (symbol->height - 3.5f * BORDER) / LETTER_HEIGHT;
    const float stepX = Min(stepY, (symbol->width - (symbol->corner > 3 ? 3 : 2) * BORDER) / steps);
    const float y = (symbol->height - LETTER_HEIGHT * stepY) / 2;
    float x = symbol->left + (symbol->width - steps * stepX) / 2;
    int i;
    symbol->line = Min(0.65f, 0.65f * stepX);
    for (i = 0; i < length; i++) {
        const char letter[2] = {name[i] >= 'a' && name[i] <= 'z' ? name[i] - 'a' + 'A' : name[i], 0};
        const char *lines = FIND(s_Letters, letter);
        if (lines)
            AddLines(symbol, lines, x, y, stepX, stepY);
        x += (LETTER_WIDTH + LETTER_GAP) * stepX;
    }
}

static void MakeSymbol(Symbol *symbol, const char *name, int width, int height, int isOnDisc)
{
    const char *sign = FIND(s_Signs, name);
    const char *shorter = FIND(s_ShortNames, name);
    const int isSquare = width == height;
    memset(symbol, 0, sizeof(*symbol));
    if (shorter)
        name = shorter;
    symbol->height = (float)height;
    symbol->width = (float)width;
    // In a wide place the button stands at the end, next to what it does.
    if (width > 2 * height)
        symbol->width = Min(symbol->width, sign ? height * 1.3f : (strlen(name) * (LETTER_WIDTH + LETTER_GAP)) + 2 * BORDER);
    symbol->left = width - symbol->width;
    symbol->corner = isOnDisc ? height / 2.0f : isSquare && s_Device == PLATFORM_DEVICE_GAMEPAD && (sign || strlen(name) == 1) ? height / 2.0f : 3;
    if (sign) {
        const float size = Min(symbol->width, symbol->height) * (isOnDisc ? 0.7f : 0.8f);
        symbol->line = 0.65f;
        if (!strcmp(sign, RING))
            symbol->ring = size * 0.32f;
        else
            AddLines(symbol, sign, symbol->left + (symbol->width - size) / 2, (symbol->height - size) / 2, size / SIGN_SIZE, size / SIGN_SIZE);
    } else {
        WriteName(symbol, name);
    }
}

static float GetDistance(const Line *line, float x, float y)
{
    const float wayX = line->toX - line->x;
    const float wayY = line->toY - line->y;
    const float length = wayX * wayX + wayY * wayY;
    float along = length > 0 ? ((x - line->x) * wayX + (y - line->y) * wayY) / length : 0;
    along = along < 0 ? 0 : Min(along, 1);
    x -= line->x + wayX * along;
    y -= line->y + wayY * along;
    return sqrtf(x * x + y * y);
}

// Below 0 inside of the lines
static float MeasureInk(const Symbol *symbol, float x, float y)
{
    const float fromX = x - symbol->left - symbol->width / 2;
    const float fromY = y - symbol->height / 2;
    float nearest = symbol->ring > 0 ? fabsf(sqrtf(fromX * fromX + fromY * fromY) - symbol->ring) : 1000;
    int i;
    for (i = 0; i < symbol->count; i++)
        nearest = Min(nearest, GetDistance(&symbol->lines[i], x, y));
    return nearest - symbol->line;
}

static float MeasureBack(const Symbol *symbol, float x, float y)
{
    float outX = fabsf(x - symbol->left - symbol->width / 2) - symbol->width / 2 + symbol->corner;
    float outY = fabsf(y - symbol->height / 2) - symbol->height / 2 + symbol->corner;
    outX = outX > 0 ? outX : 0;
    outY = outY > 0 ? outY : 0;
    return sqrtf(outX * outX + outY * outY) - symbol->corner;
}

// How much of a point is covered
static float Cover(float distance, int scale)
{
    const float part = 0.5f - distance * scale;
    return part < 0 ? 0 : Min(part, 1);
}

static uint32_t Mix(uint32_t under, uint32_t over, float part)
{
    const float overAlpha = (over >> 24) * part;
    const float underAlpha = (under >> 24) * (1 - overAlpha / 255);
    const float alpha = overAlpha + underAlpha;
    uint32_t color = (uint32_t)(alpha + 0.5f) << 24;
    int i;
    if (alpha < 0.5f)
        return under;
    for (i = 0; i < 24; i += 8)
        color |= (uint32_t)(((over >> i & 255) * overAlpha + (under >> i & 255) * underAlpha) / alpha + 0.5f) << i;
    return color;
}

static void PaintPlace(const SymbolPlace *place, uint32_t *pixels, int width, int height, int scale, const uint32_t *palette)
{
    const int left = (place->x - place->grow) * scale;
    const int top = (place->y - place->grow) * scale;
    const int across = (place->width + 2 * place->grow) * scale;
    const int down = (place->height + 2 * place->grow) * scale;
    Symbol symbol;
    int x, y;
    MakeSymbol(&symbol, s_Names[place->button], across / scale, down / scale, place->behind == BEHIND_DISC);
    for (y = top < 0 ? -top : 0; y < down && top + y < height; y++) {
        for (x = left < 0 ? -left : 0; x < across && left + x < width; x++) {
            uint32_t *to = &pixels[(top + y) * width + left + x];
            const float atX = (x + 0.5f) / scale;
            const float atY = (y + 0.5f) / scale;
            const float back = Cover(MeasureBack(&symbol, atX, atY), scale);
            const float ink = back > 0 ? Cover(MeasureInk(&symbol, atX, atY), scale) : 0;
            if (back > 0)
                *to = Mix(*to, palette[place->back], back);
            else if (!(*to >> 24) && place->behind != BEHIND_DISC)
                *to = palette[place->back] & 0xFFFFFF;
            // The lines keep the strength of the button under them, where that lets something through.
            if (ink > 0)
                *to = Mix(*to, palette[place->ink], ink);
        }
    }
}

void Symbols_Paint(const SymbolPlace *first, uint32_t *pixels, int width, int height, int scale, const uint32_t *palette)
{
    const SymbolPlace *place;
    for (place = first; IsSameTexture(first, place); place++)
        PaintPlace(place, pixels, width, height, scale, palette);
}

// What is behind the button goes on from its left side to its right one.
static void EraseRow(const SymbolPlace *place, uint32_t *row, int width, int scale)
{
    const int left = place->x * scale;
    const int right = (place->x + place->width) * scale;
    const uint32_t from = left > 0 ? row[left - 1] : right < width ? row[right] : 0;
    const uint32_t to = right < width ? row[right] : from;
    int x, i;
    for (x = left < 0 ? 0 : left; x < right && x < width; x++) {
        row[x] = 0;
        for (i = 0; place->behind == BEHIND_PICTURE && i < 32; i += 8)
            row[x] |= ((from >> i & 255) * (right - x) + (to >> i & 255) * (x - left)) / (right - left) << i;
    }
}

void Symbols_Erase(const SymbolPlace *first, uint32_t *pixels, int width, int height, int scale)
{
    const SymbolPlace *place;
    int y;
    for (place = first; IsSameTexture(first, place); place++) {
        if (place->behind == BEHIND_DISC)
            continue;
        for (y = place->y < 0 ? 0 : place->y * scale; y < (place->y + place->height) * scale && y < height; y++)
            EraseRow(place, &pixels[y * width], width, scale);
    }
}

// Copies for a renderer without a graphics card

#define COPY_COUNT 32

typedef struct SymbolCopy {
    const SymbolPlace *place;
    int version;
    int width, height;
    uint32_t palette[256];
    uint32_t *pixels;
    int usedAt;
} SymbolCopy;

static SymbolCopy s_Copies[COPY_COUNT];

static uint32_t FetchCopy(const Level *level, int u, int v)
{
    return ((const uint32_t *)level->pixels)[v * level->width + u];
}

static SymbolCopy *FindCopy(const SymbolPlace *place, const Level *level)
{
    SymbolCopy *oldest = &s_Copies[0];
    int i;
    for (i = 0; i < COPY_COUNT; i++) {
        SymbolCopy *copy = &s_Copies[i];
        if (copy->place == place && copy->version == s_Version && copy->width == level->width && copy->height == level->height &&
            !memcmp(copy->palette, level->palette, sizeof(copy->palette)))
            return copy;
        if (copy->usedAt < oldest->usedAt)
            oldest = copy;
    }
    return oldest;
}

static int FillCopy(SymbolCopy *copy, const SymbolPlace *place, const Level *level, Fetch fetch)
{
    uint32_t *pixels = realloc(copy->pixels, (size_t)level->width * level->height * 4);
    int x, y;
    copy->place = 0;
    if (!pixels)
        return 0;
    for (y = 0; y < level->height; y++) {
        for (x = 0; x < level->width; x++)
            pixels[y * level->width + x] = fetch(level, x, y);
    }
    Symbols_Erase(place, pixels, level->width, level->height, 1);
    Symbols_Paint(place, pixels, level->width, level->height, 1, level->palette);
    copy->pixels = pixels;
    copy->place = place;
    copy->version = s_Version;
    copy->width = level->width;
    copy->height = level->height;
    memcpy(copy->palette, level->palette, sizeof(copy->palette));
    return 1;
}

void Symbols_Replace(Level *level, Fetch *fetch, void (*finish)(void))
{
    static int now;
    const SymbolPlace *place = Symbols_Find(level);
    SymbolCopy *copy;
    if (!place)
        return;
    copy = FindCopy(place, level);
    if (copy->place != place || copy->version != s_Version || copy->width != level->width || copy->height != level->height ||
        memcmp(copy->palette, level->palette, sizeof(copy->palette))) {
        finish();
        if (!FillCopy(copy, place, level, *fetch))
            return;
    }
    copy->usedAt = ++now;
    level->pixels = (const uint8_t *)copy->pixels;
    level->stride = level->width * 4;
    *fetch = FetchCopy;
}
