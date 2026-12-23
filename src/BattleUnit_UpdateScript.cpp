#include "game/funcs.h"
#include "game/script.h"
#include "game/battle_unit.h"
extern "C" int ScriptContext_SetActor(int);
extern "C" int BattleUnit_ApplyFieldTint(BattleUnit*);
extern "C" int BattleUnit_UpdateScript(BattleUnit* p0){ ScriptContext_SetActor(((int)p0->actor)); if (!(((int)p0->script) == 0)) { Script_Update((Script *)((int)p0->script), 0x1); } int r2 = BattleUnit_ApplyFieldTint(p0); return r2; }
