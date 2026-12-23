#include "game/battle.h"

struct BattleUnitView : BattleUnit {
    bool active(int i) const { return (statusMask & (1u << i)) != 0; }
};

extern "C" int func_0886C54C(int, unsigned char);

extern "C" void func_0886D08C(BattleUnitView *unit, unsigned char phase)
{
    if (!unit->statusMask) return;
    for (int i = 0; i < 4; ++i) {
        if (unit->active(i)) {
            int tick = func_0886C54C(unit->statusTypes[i], phase);
            int expired = 0;
            if (tick && unit->statusTypes[i] != 3 && --unit->statusValues[i] < 0)
                expired = 1;
            if (expired) {
                unit->statusMask &= ~(1u << i);
                unit->statusValues[i] = 0;
                unit->statusTypes[i] = 0;
            }
        }
    }
}
