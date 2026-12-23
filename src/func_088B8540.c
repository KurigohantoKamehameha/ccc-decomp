#include "game/layout_funcs.h"

extern void Text_DrawFormatted(float, float, int, int, int, int, int, int,
                               const char *, int, unsigned int, int,
                               float, float, unsigned int, int, unsigned int, int, int);

void func_088B8540(Layout *l, const Vec2 *pos, const Vec2 *size,
                   const char *text, int fontSize,
                   unsigned int color, int limit, unsigned int base)
{
    int style = func_088B8188(l, 0);
    if (style < 0) {
        return;
    }

    float left = pos->x;
    float top = pos->y;
    int x = (int)size->x;
    int y = (int)size->y;
    const float scale = 1.0f;
    int font = func_088B8228(l);
    Text_DrawFormatted(left, top, x, y, 0, 0, 0, fontSize, text, limit, color, 0,
                       scale, scale, 0x200000, font, base + style, 0, 0);
}
