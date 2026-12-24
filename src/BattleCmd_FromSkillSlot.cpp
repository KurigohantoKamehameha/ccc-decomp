#include "game/battle_cmd_funcs.h"

struct S {
    char pad[0x15];
    char v[4];
};

void *BattleCmd_FromSkillSlot(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
