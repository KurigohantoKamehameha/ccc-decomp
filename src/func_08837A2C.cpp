extern "C" {
#include "game/battle.h"
}
extern "C" int D_08A28464; extern "C" void func_0886CBCC(BattleUnit *, int);
extern "C" void func_08837A2C(Battle *b){ for (int i = 0; i < 4; i++) { bool has = Battle_UnitAt(b->units, i) != 0; if (has) func_0886CBCC(Battle_UnitAt(b->units, i), 1); } D_08A28464 = 0; }
