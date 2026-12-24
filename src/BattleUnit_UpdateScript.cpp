#include "game/funcs.h"
#include "game/script.h"
#include "game/battle_unit.h"
extern "C" int ScriptContext_SetActor(int);
extern "C" int BattleUnit_ApplyFieldTint(BattleUnit *);

extern "C" void BattleUnit_UpdateScript(BattleUnit *unit)
{
    ScriptContext_SetActor(((int)unit->actor));
    if (!(((int)unit->script) == 0)) {
        Script_Update((Script *)((int)unit->script), 1);
    }
    BattleUnit_ApplyFieldTint(unit);
}
