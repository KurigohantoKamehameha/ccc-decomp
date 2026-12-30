#include "game/vfpu_funcs.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"
#include "game/layout_funcs.h"

inline Pos2W operator+(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

extern "C" void Layout_DrawTextNamed(Layout *layout, const char *part, const Vec2 *size, const char *text,
    const Vec2 *offset, int limit, unsigned int priority, unsigned int color, bool tint)
{
    int index = Layout_FindPart((Layout *)layout, (part));
    if (index < 0) {
        return;
    }
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, index, (Vec2 *)&pos);
    pos = pos + *(const Pos2W *)offset;
    LayoutColor shade;
    LayoutColor current;
    unsigned int rgba = color;
    if (!tint) {
        shade = Layout_GetPartColor(layout, index);
        rgba = shade.word;
    } else {
        current = Layout_GetPartColor(layout, index);
        rgba = (current.rgba[3] << 24) | (((rgba >> 16) & 0xFF) << 16) | (((rgba >> 8) & 0xFF) << 8) | (rgba & 0xFF);
    }
    Layout_DrawText(layout, (const Vec2 *)&pos, (const Vec2 *)size, text, rgba, limit, priority);
}
