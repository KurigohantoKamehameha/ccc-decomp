#include "game/status_menu.h"

extern "C" int Gauge_Release(void *);
extern "C" int StatusMenu_ReleaseServantGauges(StatusMenu *p0){ Gauge_Release(((char *)&p0->surfaces680[3])); int r1 = Gauge_Release(((char *)&p0->surfaces680[2].scaleX)); return r1; }
