extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"

struct Combatant {
    char pad00[0x1B90];
    int character;
};

static inline int HasUnit(BattleUnit **units, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return units[i] != 0;
}

int Battle_GetPairVoice(Battle *battle, int arg1)
{
    int result = -1;
    int kind[2], character[2];
    BattleUnit **units = battle->units;
    for (int i = 0; i < 2; ++i) {
        if (HasUnit(units, i)) {
            BattleUnit *unit = Battle_UnitAt(units, i);
            kind[i] = unit->kind;
            unit = Battle_UnitAt(units, i);
            Combatant *actor = (Combatant *)unit->actor;
            character[i] = actor->character;
        } else {
            kind[i] = -1;
            character[i] = -1;
        }
    }
    if (kind[0] == 17 && character[1] == 246)
        result = 0;
    else if (kind[0] == 18 && character[1] == 246)
        result = 1;
    else if (kind[0] == 19 && character[1] == 246)
        result = 2;
    else if (kind[0] == 20 && character[1] == 246)
        result = 3;
    else if (kind[0] == 38 &&
             (character[1] == 118 || character[1] == 121 || character[1] == 124 || character[1] == 127))
        result = 4;
    return result;
}
}
