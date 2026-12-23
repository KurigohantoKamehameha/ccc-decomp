extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
}

struct G { int f0; int f4; int f8; int fC; int f10; int f14; };
extern "C" G *D_08A286B8;
extern "C" int BattleUnit_CheckCond(BattleUnit *, int); extern "C" void PrimFilter_SetFlags(int);
extern "C" int BattleUnit_StartScreenFade(BattleUnit *u, int a, int b, int c, int mode, int k){ Battle *bt = Battle_Get(); if (bt) { int act = Battle_CurAction(bt); if (act == 11 || act == 12) { if (act == 11 && u->side == 0) return 0; if (act == 12 && u->side == 1) return 0; } } if (!BattleUnit_CheckCond(u, k)) return 0; if (!D_08A286B8) return 0; if (mode == 0) { D_08A286B8->f4 = 0; D_08A286B8->f0 = c; D_08A286B8->f8 = a; D_08A286B8->fC = b; D_08A286B8->f14 = -1; } else if (mode == 1) { PrimFilter_SetFlags(2); D_08A286B8->f4 = 0; D_08A286B8->f0 = c; D_08A286B8->f8 = -1; D_08A286B8->fC = 0xFFFFFF; D_08A286B8->f14 = 0x10003; } return 0; }
