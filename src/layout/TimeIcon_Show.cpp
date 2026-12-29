#include "game/panel_surface.h"
#include "game/time_icon.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/surface_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void TimeIcon_Show(TimeIcon *icon)
{
    unsigned int i;
    Surface *digit;
    Layout_ClearFlags(&icon->layout, g_LayoutHidden);
    Layout_PlayMotion(&icon->layout, 0xC, 1, 0);
    for (i = 0, digit = icon->digits; i < 3; i++) {
        digit->flags &= ~g_SurfaceHidden;
        digit++;
    }
}

#ifdef __cplusplus
}
#endif
