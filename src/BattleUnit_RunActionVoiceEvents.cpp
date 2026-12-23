#include "game/unit_events.h"

extern "C" void BattleUnit_ActionVoiceIf(BattleUnit *, int, int);
extern "C" int BattleUnit_RunActionVoiceEvents(BattleUnit *s){ if (s->events122C.size()) { List<UnitEvent122C>::iterator it; it = s->events122C.begin(); while (it != s->events122C.end()) { if ((*it).frame == s->frame) { UnitEvent122C e = *it; BattleUnit_ActionVoiceIf(s, e.b, e.cond); it = s->events122C.erase(it); } else ++it; } } return 0; }
