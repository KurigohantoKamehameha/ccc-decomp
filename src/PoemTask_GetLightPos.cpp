#include "game/vec.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/poem_task_funcs.h"
#include "game/poem_task_globals.h"

extern "C" {

void PoemTask_GetLightPos(Vec2W *out, char *obj)
{
    Vec2W pos;
    Layout *l = (Layout *)(obj + 0x50);
    pos.x = 0.0f;
    pos.y = 0.0f;
    Layout_GetPartPos(l, Layout_FindPart(l, D_089BD5E8), (Vec2 *)&pos);
    *out = pos;
}
}
