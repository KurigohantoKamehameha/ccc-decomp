#include "game/unit_events.h"

extern "C" void BattleUnit_StartShot(BattleUnit *, int, int, int, int);
extern "C" int BattleUnit_RunShotEvents(BattleUnit *s){ if (s && s->cameraEvents.size()) { List<UnitCameraEvent>::iterator it; it = s->cameraEvents.begin(); while (it != s->cameraEvents.end()) { if ((*it).frame == s->frame) { UnitCameraEvent e = *it; BattleUnit_StartShot(s, e.a, e.b, e.c, e.cond); it = s->cameraEvents.erase(it); } else ++it; } } return 0; }
