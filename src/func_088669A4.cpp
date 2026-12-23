#include "game/unit_events.h"

extern "C" void func_08866B28(BattleUnit *, int, int, int, int);
extern "C" int func_088669A4(BattleUnit *s){ if (s && s->cameraEvents.size()) { List<UnitCameraEvent>::iterator it; it = s->cameraEvents.begin(); while (it != s->cameraEvents.end()) { if ((*it).frame == s->frame) { UnitCameraEvent e = *it; func_08866B28(s, e.a, e.b, e.c, e.cond); it = s->cameraEvents.erase(it); } else ++it; } } return 0; }
