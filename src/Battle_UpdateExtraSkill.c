#include "game/battle.h"

int BattleUnit_IsActionDone(BattleUnit *); int Battle_CheckDown(Battle *, void *); void BattleHud_SetHelpText(int, void *, void *); int Battle_HasRevive(Battle *); void Battle_StartRevive(Battle *);
int Battle_UpdateExtraSkill(Battle *o){ BattleUnit **units = o->units; int r = 0; if (BattleUnit_IsActionDone(units[1]) && !Battle_CheckDown(o, 0)) { BattleHud_SetHelpText(o->hud, 0, 0); if (Battle_HasRevive(o)) { o->stateFlags |= 0x20; Battle_StartRevive(o); } else { o->stateFlags &= ~0x100; o->stateFlags |= 1; } } return r; }
