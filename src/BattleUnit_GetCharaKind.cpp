#include "game/battle_unit.h"

extern "C" int Chara_GetKind(int);
extern "C" int BattleUnit_GetCharaKind(BattleUnit* p0){ if (!(((int)p0->actor) != 0)) { return -1; } int r0 = Chara_GetKind(((int)p0->actor)); return r0; }
