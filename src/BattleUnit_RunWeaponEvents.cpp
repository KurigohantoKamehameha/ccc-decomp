#include "game/unit_events.h"

extern "C" void BattleUnit_ShowWeapon(BattleUnit *, int, int, int);

extern "C" int BattleUnit_RunWeaponEvents(BattleUnit *unit)
{
    if (unit->weaponEvents.size()) {
        List<UnitWeaponEvent>::iterator it;
        it = unit->weaponEvents.begin();
        while (it != unit->weaponEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitWeaponEvent e = *it;
                BattleUnit_ShowWeapon(unit, e.a, e.b, e.cond);
                it = unit->weaponEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
