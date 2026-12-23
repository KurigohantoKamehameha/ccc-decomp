#include "game/unit_events.h"

extern "C" void BattleUnit_ShowWeapon(BattleUnit *, int, int, int);
extern "C" int BattleUnit_RunWeaponEvents(BattleUnit *s){ if (s->weaponEvents.size()) { List<UnitWeaponEvent>::iterator it; it = s->weaponEvents.begin(); while (it != s->weaponEvents.end()) { if ((*it).frame == s->frame) { UnitWeaponEvent e = *it; BattleUnit_ShowWeapon(s, e.a, e.b, e.cond); it = s->weaponEvents.erase(it); } else ++it; } } return 0; }
