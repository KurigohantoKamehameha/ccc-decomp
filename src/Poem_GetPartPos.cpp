#include "game/vec.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/poem_funcs.h"
#include "game/selection_parts.h"

extern "C" {
struct O {
    char p[0xB0];
    char poem[0x60];
};

void Poem_GetPartPos(Vec2W *out, void *oArg, int name)
{
    O *o = (O *)oArg;
    struct Vec2W q;
    Layout *l;
    q.x = 0.0f;
    q.y = 0.0f;
    l = (Layout *)o->poem;
    Layout_GetPartPos(l, Layout_FindPart(l, name), (Vec2 *)&q);
    *out = q;
}
}
