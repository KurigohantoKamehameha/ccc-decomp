#include "painter.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct Glyph {
    unsigned short letter;
    short advance;
    // Where its points start in s_Outlines, and how many outlines it has
    int start;
    int outlines;
} Glyph;

#include "letters.h"

#define CORNER_STEPS 8
#define QUARTER 1.57079633f
#define CURVE_LENGTH 3.0f
#define LONGEST_LINE 256
// Letters that may not start a line, in UTF-8
#define NEVER_FIRST "。、」）？！ーっゃゅょァィゥェォッャュョ"

static uint32_t *s_Pixels;
// How much of each point a shape covers, as the difference to the point before
static float *s_Cover;
static int s_Width, s_Height, s_Room;
static float s_Scale, s_Left, s_Top;
static int s_FirstX, s_FirstY, s_LastX, s_LastY;

int Painter_Start(int width, int height)
{
    if (width < 1 || height < 1)
        return 0;
    if ((width + 2) * height > s_Room) {
        free(s_Pixels);
        free(s_Cover);
        s_Room = (width + 2) * height;
        s_Pixels = malloc((size_t)s_Room * sizeof(*s_Pixels));
        s_Cover = calloc((size_t)s_Room, sizeof(*s_Cover));
        if (!s_Pixels || !s_Cover) {
            free(s_Pixels);
            free(s_Cover);
            s_Pixels = 0;
            s_Cover = 0;
            s_Room = 0;
            return 0;
        }
    }
    s_Width = width;
    s_Height = height;
    s_Scale = fminf((float)width / PAINTER_WIDTH, (float)height / PAINTER_HEIGHT);
    s_Left = (width - PAINTER_WIDTH * s_Scale) / 2;
    s_Top = (height - PAINTER_HEIGHT * s_Scale) / 2;
    s_FirstX = width;
    s_FirstY = height;
    s_LastX = s_LastY = -1;
    return 1;
}

const uint32_t *Painter_GetPixels(void)
{
    return s_Pixels;
}

static uint32_t ToPixel(uint32_t color)
{
    return 0xFF000000u | (color & 0xFF00) | (color & 0xFF) << 16 | (color >> 16 & 0xFF);
}

void Painter_FillWindow(uint32_t color)
{
    int i;
    for (i = 0; i < s_Width * s_Height; i++)
        s_Pixels[i] = ToPixel(color);
}

// Adds what one row of a line covers: from x to toX, over `height` of the row's height.
static void AddRow(int y, float x, float toX, float height)
{
    float *row = s_Cover + y * (s_Width + 2);
    const float left = fminf(x, toX), right = fmaxf(x, toX);
    const int first = (int)left, last = (int)ceilf(right);
    if (last <= first + 1) {
        const float share = (left + right) / 2 - first;
        row[first] += height * (1 - share);
        row[first + 1] += height * share;
        return;
    } else {
        const float slope = 1 / (right - left);
        const float start = 1 - (left - first);
        float before = slope * start * start / 2, all = before;
        int i;
        row[first] += height * before;
        for (i = first + 1; i < last - 1; i++) {
            const float now = slope * ((i + 1 - left) - 0.5f);
            row[i] += height * (now - before);
            all += now - before;
            before = now;
        }
        {
            const float end = right - (last - 1);
            const float now = 1 - slope * end * end / 2;
            row[last - 1] += height * (now - before);
            all += now - before;
            row[last] += height * (1 - all);
        }
    }
}

static float Limit(float value, float most)
{
    return value < 0 ? 0 : value > most ? most : value;
}

// A side of a shape, in points of the window. Every shape is closed, so what lies left or right of the window may move to its edge.
static void AddLine(float x, float y, float toX, float toY)
{
    const float way = toY > y ? 1.0f : -1.0f;
    float top = fminf(y, toY), bottom = fmaxf(y, toY);
    const float topX = y < toY ? x : toX;
    const float slope = top == bottom ? 0 : (y < toY ? toX - x : x - toX) / (bottom - top);
    const float startY = top;
    int row;
    top = Limit(top, (float)s_Height);
    bottom = Limit(bottom, (float)s_Height);
    if (top >= bottom)
        return;
    for (row = (int)top; row < s_Height && row < bottom; row++) {
        const float from = fmaxf(top, (float)row), to = fminf(bottom, (float)row + 1);
        const float fromX = Limit(topX + slope * (from - startY), (float)s_Width);
        const float endX = Limit(topX + slope * (to - startY), (float)s_Width);
        AddRow(row, fromX, endX, way * (to - from));
        s_FirstX = (int)fminf((float)s_FirstX, fminf(fromX, endX));
        s_LastX = (int)fmaxf((float)s_LastX, fmaxf(fromX, endX));
    }
    s_FirstY = (int)top < s_FirstY ? (int)top : s_FirstY;
    s_LastY = row - 1 > s_LastY ? row - 1 : s_LastY;
}

static void Fill(uint32_t color)
{
    const uint32_t pixel = ToPixel(color);
    const float strength = (color >> 24) / 255.0f;
    int x, y;
    for (y = s_FirstY; y <= s_LastY; y++) {
        float *cover = s_Cover + y * (s_Width + 2);
        uint32_t *row = s_Pixels + y * s_Width;
        float sum = 0;
        for (x = s_FirstX; x < s_Width && x <= s_LastX + 1; x++) {
            uint32_t share, old, mixed;
            sum += cover[x];
            share = (uint32_t)(fminf(fabsf(sum), 1) * strength * 256 + 0.5f);
            if (!share)
                continue;
            old = row[x];
            mixed = ((old & 0xFF00FF) * (256 - share) + (pixel & 0xFF00FF) * share) >> 8 & 0xFF00FF;
            row[x] = 0xFF000000u | mixed | (((old & 0xFF00) * (256 - share) + (pixel & 0xFF00) * share) >> 8 & 0xFF00);
        }
        memset(cover + s_FirstX, 0, (size_t)(s_LastX + 2 - s_FirstX) * sizeof(*cover));
    }
    s_FirstX = s_Width;
    s_FirstY = s_Height;
    s_LastX = s_LastY = -1;
}

// `way` is 1 or -1. A box of the other way inside another one is a hole.
static void AddBox(float x, float y, float width, float height, float round, int way)
{
    const float centres[4][2] = {{width - round, height - round}, {round, height - round}, {round, round}, {width - round, round}};
    const int steps = round > 0 ? CORNER_STEPS : 0;
    float points[4 * (CORNER_STEPS + 1)][2];
    int count = 0, i, k;
    for (i = 0; i < 4; i++) {
        for (k = 0; k <= steps; k++) {
            const float angle = QUARTER * (i + (steps ? (float)k / steps : 0));
            points[count][0] = s_Left + (x + centres[i][0] + cosf(angle) * round) * s_Scale;
            points[count++][1] = s_Top + (y + centres[i][1] + sinf(angle) * round) * s_Scale;
        }
    }
    for (i = 0; i < count; i++) {
        const float *a = points[i], *b = points[(i + 1) % count];
        if (way > 0)
            AddLine(a[0], a[1], b[0], b[1]);
        else
            AddLine(b[0], b[1], a[0], a[1]);
    }
}

void Painter_FillBox(float x, float y, float width, float height, float round, uint32_t color)
{
    AddBox(x, y, width, height, round, 1);
    Fill(color);
}

void Painter_DrawFrame(float x, float y, float width, float height, float round, float thickness, uint32_t color)
{
    AddBox(x, y, width, height, round, 1);
    AddBox(x + thickness, y + thickness, width - 2 * thickness, height - 2 * thickness, fmaxf(round - thickness, 0), -1);
    Fill(color);
}

void Painter_DrawLine(float x, float y, float toX, float toY, float thickness, uint32_t color)
{
    const float length = hypotf(toX - x, toY - y);
    const float aX = (toY - y) / length * thickness / 2, aY = (x - toX) / length * thickness / 2;
    const float corners[4][2] = {{x + aX, y + aY}, {x - aX, y - aY}, {toX - aX, toY - aY}, {toX + aX, toY + aY}};
    int i;
    for (i = 0; i < 4; i++) {
        const float *a = corners[i], *b = corners[(i + 1) % 4];
        AddLine(s_Left + a[0] * s_Scale, s_Top + a[1] * s_Scale, s_Left + b[0] * s_Scale, s_Top + b[1] * s_Scale);
    }
    Fill(color);
}

// Letters outside the first 65,536 are in no text here.
static int ReadLetter(const char **text)
{
    const unsigned char *p = (const unsigned char *)*text;
    if (p[0] >= 0xE0 && p[1] && p[2]) {
        *text += 3;
        return (p[0] & 15) << 12 | (p[1] & 63) << 6 | (p[2] & 63);
    }
    if (p[0] >= 0xC0 && p[1]) {
        *text += 2;
        return (p[0] & 31) << 6 | (p[1] & 63);
    }
    *text += 1;
    return p[0];
}

static const Glyph *FindIn(const Glyph *glyphs, int count, int letter)
{
    int low = 0, high = count - 1;
    while (low < high) {
        const int middle = (low + high) / 2;
        if (glyphs[middle].letter < letter)
            low = middle + 1;
        else
            high = middle;
    }
    return glyphs[low].letter == letter ? &glyphs[low] : 0;
}

static const Glyph *FindGlyph(PainterFont font, int letter)
{
    const Glyph *glyph = font == FONT_TITLE ? FindIn(s_TitleGlyphs, TITLE_GLYPHS, letter) :
        font == FONT_CHINESE            ? FindIn(s_ChineseGlyphs, CHINESE_GLYPHS, letter) :
                                          0;
    if (!glyph)
        glyph = FindIn(s_TextGlyphs, TEXT_GLYPHS, letter);
    return glyph ? glyph : FindIn(s_TextGlyphs, TEXT_GLYPHS, '?');
}

static void AddCurve(float x, float y, float midX, float midY, float toX, float toY)
{
    const int steps = 1 + (int)(sqrtf(hypotf(x - 2 * midX + toX, y - 2 * midY + toY)) / CURVE_LENGTH * 2);
    float lastX = x, lastY = y;
    int i;
    for (i = 1; i <= steps; i++) {
        const float t = (float)i / steps, u = 1 - t;
        const float nextX = u * u * x + 2 * u * t * midX + t * t * toX;
        const float nextY = u * u * y + 2 * u * t * midY + t * t * toY;
        AddLine(lastX, lastY, nextX, nextY);
        lastX = nextX;
        lastY = nextY;
    }
}

// Points on the outline are even numbers, those that pull a curve are odd ones. Every outline starts with one of the first kind.
static const short *AddOutline(const short *points, float left, float base, float scale)
{
    const int count = *points++;
    const float startX = left + (points[0] >> 1) * scale, startY = base - points[1] * scale;
    float x = startX, y = startY, midX = 0, midY = 0;
    int isCurve = 0, i;
    for (i = 1; i <= count; i++) {
        const short *point = points + i % count * 2;
        const float nextX = left + (point[0] >> 1) * scale, nextY = base - point[1] * scale;
        const int isPulling = point[0] & 1;
        if (!isPulling) {
            if (isCurve)
                AddCurve(x, y, midX, midY, nextX, nextY);
            else
                AddLine(x, y, nextX, nextY);
            x = nextX;
            y = nextY;
        } else if (isCurve) {
            AddCurve(x, y, midX, midY, (midX + nextX) / 2, (midY + nextY) / 2);
            x = (midX + nextX) / 2;
            y = (midY + nextY) / 2;
        }
        midX = nextX;
        midY = nextY;
        isCurve = isPulling;
    }
    return points + count * 2;
}

void Painter_DrawText(PainterFont font, float size, float x, float y, uint32_t color, const char *text)
{
    const float scale = size * s_Scale / LETTER_UNITS;
    x = s_Left + x * s_Scale;
    y = s_Top + y * s_Scale;
    while (*text) {
        const Glyph *glyph = FindGlyph(font, ReadLetter(&text));
        const short *points = s_Outlines + glyph->start;
        int i;
        for (i = 0; i < glyph->outlines; i++)
            points = AddOutline(points, x, y, scale);
        Fill(color);
        x += glyph->advance * scale;
    }
}

float Painter_GetTextWidth(PainterFont font, float size, const char *text)
{
    float width = 0;
    while (*text)
        width += FindGlyph(font, ReadLetter(&text))->advance * size / LETTER_UNITS;
    return width;
}

static int CanBreakBefore(const char *text, int letter)
{
    char bytes[4] = {0};
    if (letter < 0x2E80 || strlen(text) < 3)
        return 0;
    memcpy(bytes, text, 3);
    return !strstr(NEVER_FIRST, bytes);
}

int Painter_DrawParagraph(PainterFont font, float size, float x, float y, float width, float lineHeight, uint32_t color, const char *text)
{
    char line[LONGEST_LINE];
    int lines = 0;
    while (*text) {
        const char *next = text, *end = 0;
        float wide = 0;
        size_t length;
        while (*next && *next != '\n') {
            const char *start = next;
            const int letter = ReadLetter(&next);
            if (letter == ' ' || (start > text && CanBreakBefore(start, letter)))
                end = start;
            wide += FindGlyph(font, letter)->advance * size / LETTER_UNITS;
            if (letter != ' ' && wide > width && end) {
                next = end;
                break;
            }
        }
        length = (size_t)(next - text) < sizeof(line) ? (size_t)(next - text) : sizeof(line) - 1;
        memcpy(line, text, length);
        line[length] = 0;
        Painter_DrawText(font, size, x, y + lines * lineHeight, color, line);
        lines++;
        text = next;
        while (*text == ' ' || (*text == '\n' && text == next))
            text++;
    }
    return lines;
}
