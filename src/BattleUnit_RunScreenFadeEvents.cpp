#include "game/unit_events.h"

extern "C" void BattleUnit_StartScreenFade(BattleUnit *, int, int, int, int, int);
extern "C" int BattleUnit_RunScreenFadeEvents(BattleUnit *s){ if (s->events121C.size()) { List<UnitEvent121C>::iterator it; it = s->events121C.begin(); while (it != s->events121C.end()) { if ((*it).frame == s->frame) { UnitEvent121C e = *it; BattleUnit_StartScreenFade(s, e.a, e.b, e.c, e.d, e.cond); it = s->events121C.erase(it); } else ++it; } } return 0; }
