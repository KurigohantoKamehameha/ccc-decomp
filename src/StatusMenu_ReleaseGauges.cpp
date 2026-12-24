#include "game/status_menu.h"

extern "C" int Gauge_Release(void *);
extern "C" int StatusMenu_ReleaseGauges(StatusMenu *p0){ Gauge_Release(((char *)&p0->surfaces240[0].f30)); int r1 = Gauge_Release(((char *)&p0->surfaces1A0[1].height)); return r1; }
