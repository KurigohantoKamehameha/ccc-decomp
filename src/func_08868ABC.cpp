#include "game/unit_events.h"

extern "C" void func_08868C30(BattleUnit *, int, int, int);
extern "C" int func_08868ABC(BattleUnit *s){ if (s->handEvents.size()) { List<UnitHandEvent>::iterator it; it = s->handEvents.begin(); while (it != s->handEvents.end()) { if ((*it).frame == s->frame) { UnitHandEvent e = *it; func_08868C30(s, e.a, e.b, e.cond); it = s->handEvents.erase(it); } else ++it; } } return 0; }
