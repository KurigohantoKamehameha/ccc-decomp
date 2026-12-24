#include "game/prim_task_funcs.h"

extern "C" int GfxCmd_FlushBack(int, int, int, int);

void PrimTask_Draw(int a, int b, int c, int d)
{
    GfxCmd_FlushBack(a, b, c, d);
}
