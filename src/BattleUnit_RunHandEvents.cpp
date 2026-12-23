#include "game/unit_events.h"

extern "C" void BattleUnit_SetHands(BattleUnit *, int, int, int);
extern "C" int BattleUnit_RunHandEvents(BattleUnit *s){ if (s->handEvents.size()) { List<UnitHandEvent>::iterator it; it = s->handEvents.begin(); while (it != s->handEvents.end()) { if ((*it).frame == s->frame) { UnitHandEvent e = *it; BattleUnit_SetHands(s, e.a, e.b, e.cond); it = s->handEvents.erase(it); } else ++it; } } return 0; }
