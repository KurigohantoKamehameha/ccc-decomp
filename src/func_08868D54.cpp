#include "game/unit_events.h"

extern "C" void func_08868EC8(BattleUnit *, int, int, int);
extern "C" int func_08868D54(BattleUnit *s){ if (s->weaponEvents.size()) { List<UnitWeaponEvent>::iterator it; it = s->weaponEvents.begin(); while (it != s->weaponEvents.end()) { if ((*it).frame == s->frame) { UnitWeaponEvent e = *it; func_08868EC8(s, e.a, e.b, e.cond); it = s->weaponEvents.erase(it); } else ++it; } } return 0; }
