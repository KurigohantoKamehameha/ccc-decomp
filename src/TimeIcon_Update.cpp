#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/time_icon_funcs.h"
#include "game/layout_globals.h"
#include "game/surface_globals.h"
extern "C" {

void TimeIcon_Update(void *arg0)
{
    unsigned int var_a0;
    void *temp_s2;
    temp_s2 = (void *)(((signed char *)arg0) + 0x50);
    if (Layout_HasFlags((Layout *)temp_s2, g_LayoutHidden) == 0) {
        if (((((Layout *)(((signed char *)arg0) + 0x50))->motion) == 0xD) && (Layout_IsMotionStop((Layout *)temp_s2) != 0)) {
            Layout_SetFlags((Layout *)temp_s2, g_LayoutHidden);
            var_a0 = 0;
            arg0 = (void *)(((signed char *)arg0) + 0xB0);
            do {
                var_a0 += 1;
                *((int *)(((signed char *)arg0) + 0x34)) =
                    (int)((*((int *)(((signed char *)arg0) + 0x34))) | g_SurfaceHidden);
                arg0 = (void *)(((signed char *)arg0) + 0x50);
            } while (var_a0 < 3U);
        }
        Layout_Update((Layout *)temp_s2);
    }
}
}
