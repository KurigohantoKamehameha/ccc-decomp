#include "game/battle_unit.h"

struct BattleUnitView : BattleUnit {
    bool has(unsigned int m) { return (condFlags & m) != 0; }
};

extern "C" int BattleUnit_CheckCond(BattleUnitView *o, int k){ int r = 0; if (k == 0) { r = 1; } else if (k == 1 && (o->condFlags & 1)) { r = 1; } else if (k == 2 && o->has(2)) { r = 1; } else if (k == 3 && o->has(4)) { r = 1; } else if (k == 5 && o->has(0x10)) { r = 1; } else if (k == 7 && o->has(0x40)) { r = 1; } return r; }
