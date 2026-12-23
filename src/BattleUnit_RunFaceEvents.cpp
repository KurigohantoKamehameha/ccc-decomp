#include "game/unit_events.h"

extern "C" void BattleUnit_SelectFace(BattleUnit *, int, int);
extern "C" int BattleUnit_RunFaceEvents(BattleUnit *s){ if (s->events120C.size()) { List<UnitEvent120C>::iterator it; it = s->events120C.begin(); while (it != s->events120C.end()) { if ((*it).frame == s->frame) { UnitEvent120C e = *it; BattleUnit_SelectFace(s, e.b, e.cond); it = s->events120C.erase(it); } else ++it; } } return 0; }
