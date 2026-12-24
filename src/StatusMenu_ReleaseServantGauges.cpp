#include "game/status_menu.h"
#include "game/status_menu_funcs.h"

extern "C" int Gauge_Release(void *);

void StatusMenu_ReleaseServantGauges(StatusServantPanel *panel)
{
    Gauge_Release(((char *)&panel->mpGauge));
    Gauge_Release(((char *)&panel->hpGauge));
}
