#include "game/vec.h"

extern "C" void Text_Draw(float, float, int, int, const char *, int, unsigned int, float, float, int, unsigned int, int, int, int, int);

extern "C" void func_088BA63C(const Vec2 *origin, const Vec2 *scale, const Vec2 *clip,
                              const char *text, unsigned int color, int font, int style, int align)
{
    Vec2 at = *clip;
    Vec2 pos = *origin;
    Vec2 size = *scale;
    Vec2 scaled = size;
    Text_Draw(pos.x, pos.y, (int)at.x, (int)at.y, text, align, color, scaled.x, scaled.y, 0, 0x200000, font, style, 0, 0);
}
