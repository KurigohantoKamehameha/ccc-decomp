#include "game/vec.h"

extern void Text_DrawFormatted(int, int, void *, void *, void *, int, const char *, int, int, void *, unsigned int, int, int, int, int, float, float, float, float);

void Text_DrawFormattedVec(const Vec2 *origin, const Vec2 *scale, const Vec2 *clip,
                   const char *format, int align, int color, int font, int style, int limit)
{
    float left = origin->x;
    float top = origin->y;
    float width = scale->x;
    float height = scale->y;
    int x = (int)clip->x;
    int y = (int)clip->y;
    Text_DrawFormatted(x, y, 0, 0, 0, align, format, limit, color, 0, 0x200000, font, style, 0, 0,
                       left, top, width, height);
}
