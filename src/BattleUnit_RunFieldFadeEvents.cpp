#include "game/unit_events.h"

extern "C" void BattleUnit_StartFieldFade(BattleUnit *, int, int, int);
extern "C" int BattleUnit_RunFieldFadeEvents(BattleUnit *s){ if (s->events1224.size()) { List<UnitEvent1224>::iterator it; it = s->events1224.begin(); while (it != s->events1224.end()) { if ((*it).frame == s->frame) { UnitEvent1224 e = *it; BattleUnit_StartFieldFade(s, e.a, e.c, 0); it = s->events1224.erase(it); } else ++it; } } return 0; }
