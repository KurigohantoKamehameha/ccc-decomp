#include "game/status_menu.h"

extern "C" int Gauge_Release(void *);
extern "C" int StatusMenu_ReleaseServantGauges(StatusServantPanel *p0){ Gauge_Release(((char *)&p0->mpGauge)); int r1 = Gauge_Release(((char *)&p0->hpGauge)); return r1; }
