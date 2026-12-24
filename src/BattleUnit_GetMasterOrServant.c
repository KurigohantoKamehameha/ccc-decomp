#include "game/battle_unit.h"

int Chara_GetKind(int);
void *BattleUnit_GetMasterOrServant(struct BattleUnit *o, int i){ int k = o->actor; void *r = 0; switch (i) { case 0: if (!Chara_GetKind(k)) r = o; else r = o->master; break; case 1: if (!Chara_GetKind(k)) r = o->servant; else r = o; break; } return r; }
