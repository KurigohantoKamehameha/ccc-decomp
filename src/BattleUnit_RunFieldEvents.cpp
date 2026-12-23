#include "game/unit_events.h"

extern "C" void BattleUnit_ChangeField(BattleUnit *, int, int);
extern "C" int BattleUnit_RunFieldEvents(BattleUnit *s){ if (s->events1218.size()) { List<UnitEvent1218>::iterator it; it = s->events1218.begin(); while (it != s->events1218.end()) { if ((*it).frame == s->frame) { UnitEvent1218 e = *it; BattleUnit_ChangeField(s, e.b, e.cond); it = s->events1218.erase(it); } else ++it; } } return 0; }
