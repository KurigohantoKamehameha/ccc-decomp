#include "game/vec.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/poem_task_funcs.h"
#include "game/selection_parts.h"

extern "C" {
extern const char D_089BD5E8[1];

void PoemTask_GetLightPos(Vec2W *out, char *obj)
{
    Vec2W pos;
    Layout *l = (Layout *)(obj + 0x50);
    pos.x = 0.0f;
    pos.y = 0.0f;
    Layout_GetPartPos(l, Layout_FindPart(l, (int)D_089BD5E8), (Vec2 *)&pos);
    *out = pos;
}
}
