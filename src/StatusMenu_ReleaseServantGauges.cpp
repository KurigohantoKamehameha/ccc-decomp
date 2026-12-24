#include "game/status_menu.h"

extern "C" int Gauge_Release(void *);

extern "C" int StatusMenu_ReleaseServantGauges(StatusServantPanel *panel)
{
    Gauge_Release(((char *)&panel->mpGauge));
    int result = Gauge_Release(((char *)&panel->hpGauge));
    return result;
}
