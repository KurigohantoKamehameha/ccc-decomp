#include "game/event_ui.h"

extern "C" int EventUI_PlayMotion(EventUI*, int, int);
extern "C" int EventUI_SetMotion(EventUI* p0, int p1, int p2){ p0->motion = p1; p0->keepMotion = (p2 & 0xFF); int r0 = EventUI_PlayMotion(p0, p1, (p2 & 0xFF)); return r0; }
