#include "game/save.h"
void Chara_RecalcMaxMp(void *, int);
void Chara_FillMp(void *, int, int);
void func_0881788C(void *p)
{
    Chara_RecalcMaxMp(p, 0);
    if (g_GameState.flags & 0x40)
        Chara_FillMp(p, 1, 0);
    else
        Chara_FillMp(p, 0, 0);
}
