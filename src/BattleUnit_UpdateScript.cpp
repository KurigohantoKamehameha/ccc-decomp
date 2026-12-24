#include "game/script.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"

void BattleUnit_UpdateScript(BattleUnit *unit)
{
    ScriptContext_SetActor(unit->actor);
    if (!(((int)unit->script) == 0)) {
        Script_Update((Script *)((int)unit->script), 1);
    }
    BattleUnit_ApplyFieldTint(unit);
}
