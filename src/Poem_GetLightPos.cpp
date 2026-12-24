#include "game/vec.h"
#include "game/poem_funcs.h"

extern "C" {
extern char D_089BD554[1];

void Poem_GetLightPos(Vec2W *out, int a)
{
    struct Vec2W q;
    Poem_GetPartPos(&q, (void *)a, (int)D_089BD554);
    *out = q;
}
}
