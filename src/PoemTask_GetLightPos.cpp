#include "game/funcs.h"
#include "game/vec.h"
#include "game/layout.h"

extern "C" {
extern const char D_089BD5E8[1];

void PoemTask_GetLightPos(Vec2W *out, char *obj)
{
    Vec2W pos;
    Layout *l = (Layout *)(obj + 0x50);
    pos.x = 0.0f;
    pos.y = 0.0f;
    Layout_GetPartPos(l, Layout_FindPart(l, (int)D_089BD5E8), &pos);
    *out = pos;
}
}
