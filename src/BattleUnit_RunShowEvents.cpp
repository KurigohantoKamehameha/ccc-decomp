#include "game/unit_events.h"

extern "C" void BattleUnit_Show(BattleUnit *, unsigned char, int, int);
extern "C" int BattleUnit_RunShowEvents(BattleUnit *s){ if (s->events11E0.size()) { List<UnitEvent11E0>::iterator it; it = s->events11E0.begin(); while (it != s->events11E0.end()) { if ((*it).frame == s->frame) { UnitEvent11E0 e = *it; BattleUnit_Show(s, e.a, e.b, e.cond); it = s->events11E0.erase(it); } else ++it; } } return 0; }
