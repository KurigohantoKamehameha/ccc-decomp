extern "C" {
#include "game/battle.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_ids.h"

static inline bool HasFlag(Battle *battle, int mask)
{
    return (battle->timeFlags & mask) != 0;
}

int Battle_HadHouguCmd(int index)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    int found = 0;
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    if (unit->kind == CHARA_ARCHER_3) {
        if (!HasFlag(battle, 0x20) && HasFlag(battle, 0x10)) {
            battle->timeFlags |= 0x20;
            return 1;
        }
        return 0;
    }
    int i = 0;
    BattleSide *sides = battle->side;
    int *commands = sides[index].lastCmds;
    unsigned char *enabled = sides[index].prevSkillUsed;
    for (; i < 6; ++i, ++commands) {
        if (BattleCmd_IsHougu(*commands) && enabled[i]) {
            found = 1;
            break;
        }
    }
    return found;
}
}
