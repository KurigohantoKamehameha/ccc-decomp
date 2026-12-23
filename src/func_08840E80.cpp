#include "game/funcs.h"
#include "game/script.h"
#include "game/battle_unit.h"
extern "C" int ScriptContext_SetActor(int);
extern "C" int func_08843B68(BattleUnit*);
extern "C" int func_08840E80(BattleUnit* p0){ ScriptContext_SetActor(((int)p0->actor)); if (!(((int)p0->script) == 0)) { Script_Update((Script *)((int)p0->script), 0x1); } int r2 = func_08843B68(p0); return r2; }
