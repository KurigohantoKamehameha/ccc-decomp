#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Chara_GetSkill(int, int, int, int);
int Battle_StartSkill(signed char *, int, int);
extern int D_98967F;

void Battle_StartPlayerHougu(signed char *battle)
{
    Var_AddClamp(0x29, 1, 0, (int)(&D_98967F));
    Battle_StartSkill(battle, 0, Chara_GetSkill(*(*(int **)((char *)battle + 0xF4)), 0xA, 1, 0));
}

#ifdef __cplusplus
}
#endif
