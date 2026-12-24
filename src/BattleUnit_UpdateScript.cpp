#include "game/funcs.h"
#include "game/script.h"
#include "game/battle_unit.h"
extern "C" int ScriptContext_SetActor(int);
extern "C" int BattleUnit_ApplyFieldTint(BattleUnit *);

extern "C" int BattleUnit_UpdateScript(BattleUnit *unit)
{
    ScriptContext_SetActor(((int)unit->actor));
    if (!(((int)unit->script) == 0)) {
        Script_Update((Script *)((int)unit->script), 1);
    }
    int result = BattleUnit_ApplyFieldTint(unit);
    return result;
}
