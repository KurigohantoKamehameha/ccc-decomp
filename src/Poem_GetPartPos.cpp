#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct O {
    char p[0xB0];
    char poem[0x60];
};

int Layout_FindPart(Layout *, int);
void Layout_GetPartPos(Layout *, int, struct Vec2W *);

void Poem_GetPartPos(Vec2W *out, void *oArg, int name)
{
    O *o = (O *)oArg;
    struct Vec2W q;
    Layout *l;
    q.x = 0.0f;
    q.y = 0.0f;
    l = (Layout *)o->poem;
    Layout_GetPartPos(l, Layout_FindPart(l, name), &q);
    *out = q;
}
}
