#include "game/save_funcs.h"

extern "C" char g_Save[1];
extern "C" void CharaParam_SetLevel(int, void *, void *);

void Save_RecalcParams(int a)
{
    CharaParam_SetLevel(a, g_Save + 0xEB0, g_Save + 0xCC4);
}
