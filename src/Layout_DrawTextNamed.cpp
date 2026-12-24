#include "game/funcs.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"

typedef union Color
{
    unsigned int word;
    unsigned char rgba[4];
} Color;

extern "C" Pos2 *Vfpu_Vec2Add(Pos2 *, const Pos2 *, const Pos2 *);
extern "C" Color Layout_GetPartColor(Layout *, int);
extern "C" void Layout_DrawText(Layout *, const Pos2 *, const Size2 *, const char *, unsigned int, int, unsigned int);

inline Pos2 operator+(const Pos2 &a, const Pos2 &b)
{
    Pos2 r;
    Vfpu_Vec2Add(&r, &a, &b);
    return r;
}

extern "C" void Layout_DrawTextNamed(Layout *layout, const char *part, const Size2 *size, const char *text, const Pos2 *offset, int limit, unsigned int base, unsigned int color, unsigned char tint)
{
    int index = Layout_FindPart(layout, (int)(part));
    if (index < 0) {
        return;
    }
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, index, &pos);
    pos = pos + *offset;
    Color shade;
    Color current;
    unsigned int rgba = color;
    if (!tint) {
        shade = Layout_GetPartColor(layout, index);
        rgba = shade.word;
    } else {
        current = Layout_GetPartColor(layout, index);
        rgba = (current.rgba[3] << 24) | (((rgba >> 16) & 0xFF) << 16) | (((rgba >> 8) & 0xFF) << 8) | (rgba & 0xFF);
    }
    Layout_DrawText(layout, &pos, size, text, rgba, limit, base);
}
