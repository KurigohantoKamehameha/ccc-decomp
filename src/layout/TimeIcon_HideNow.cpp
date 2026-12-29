#include "game/panel_surface.h"
#include "game/time_icon.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/surface_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void TimeIcon_HideNow(TimeIcon *icon)
{
    unsigned int i;
    Surface *digit;
    Layout_SetFlags(&icon->layout, g_LayoutHidden);
    for (i = 0, digit = icon->digits; i < 3; i++, digit++)
        digit->flags |= g_SurfaceHidden;
}

#ifdef __cplusplus
}
#endif
