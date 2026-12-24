#include "game/actor_funcs.h"
#include "game/master_funcs.h"
#include "game/player_funcs.h"

int Player_GetSkillCount(void)
{
    int r0 = (int)Actor_FindByKind(0);
    int r1 = Master_CountEquipSkills((Actor *)r0, 1);
    return r1;
}
