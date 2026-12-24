#include "game/layout_funcs.h"

extern void Text_DrawFormatted(float, float, int, int, int, int, int, int,
                               const char *, int, unsigned int, int,
                               float, float, unsigned int, int, unsigned int, int, int);

void Layout_DrawWrappedText(Layout *layout, const Vec2 *pos, const Vec2 *size,
                   const char *text, int wrapWidth, int lineHeight, int visibleCount, int fontSize,
                   unsigned int color, int limit, unsigned int base)
{
    int style = Layout_GetPartPriority(layout, 0);
    if (style < 0) {
        return;
    }

    float left = pos->x;
    float top = pos->y;
    int x = (int)size->x;
    int y = (int)size->y;
    const float scale = 1.0f;
    int font = Layout_GetLayer(layout);
    Text_DrawFormatted(left, top, x, y, wrapWidth, lineHeight, visibleCount, fontSize, text, limit, color, 0,
                       scale, scale, 0x200000, font, base + style, 0, 0);
}
