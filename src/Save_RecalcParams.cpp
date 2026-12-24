#include "game/save_funcs.h"
#include "game/save.h"

extern "C" void CharaParam_SetLevel(int, void *, void *);

void Save_RecalcParams(int a)
{
    CharaParam_SetLevel(a, ((char *)&g_Save) + 0xEB0, ((char *)&g_Save) + 0xCC4);
}
