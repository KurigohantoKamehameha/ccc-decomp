#include "game/unit_events.h"

extern "C" void BattleUnit_ShowProp(BattleUnit *, unsigned char, int, int);
extern "C" int BattleUnit_RunPropShowEvents(BattleUnit *s){ if (s->events1244.size()) { List<UnitEvent1244>::iterator it = s->events1244.begin(); while (it != s->events1244.end()) { if ((*it).frame == s->frame) { UnitEvent1244 e = *it; BattleUnit_ShowProp(s, e.a, e.b, e.cond); it = s->events1244.erase(it); } else ++it; } } return 0; }
