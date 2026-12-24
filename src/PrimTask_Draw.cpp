#include "game/prim_task_funcs.h"

extern "C" int GfxCmd_FlushBack(int, int, int, int);

int PrimTask_Draw(int a, int b, int c, int d)
{
    return GfxCmd_FlushBack(a, b, c, d);
}
