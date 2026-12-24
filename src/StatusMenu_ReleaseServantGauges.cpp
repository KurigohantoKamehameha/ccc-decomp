#include "game/status_menu.h"
#include "game/status_menu_funcs.h"

extern "C" int Gauge_Release(void *);

int StatusMenu_ReleaseServantGauges(StatusServantPanel *panel)
{
    Gauge_Release(((char *)&panel->mpGauge));
    int result = Gauge_Release(((char *)&panel->hpGauge));
    return result;
}
