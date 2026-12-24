#include "game/battle_funcs.h"
#include "game/chara_funcs.h"
#include "game/var_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Battle_StartPlayerHougu(signed char *battle)
{
    Var_AddClamp(0x29, 1, 0, 0x98967F);
    Battle_StartSkill((Battle *)battle, 0, Chara_GetSkill(*(*(int **)((char *)battle + 0xF4)), 0xA, 1, 0));
}

#ifdef __cplusplus
}
#endif
