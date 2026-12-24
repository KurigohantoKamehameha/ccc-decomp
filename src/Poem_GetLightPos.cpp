#include "game/vec.h"

extern "C" {
extern char D_089BD554[1];
void Poem_GetPartPos(struct Vec2W *, int, char *);

void Poem_GetLightPos(struct Vec2W *out, int a)
{
    struct Vec2W q;
    Poem_GetPartPos(&q, a, D_089BD554);
    *out = q;
}
}
