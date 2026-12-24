#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
extern "C" {

int Layout_HasFlags(void *, int);
int Layout_Update(void *);
extern int g_SurfaceHidden;
extern int g_LayoutHidden;

void TimeIcon_Update(void *arg0)
{
    unsigned int var_a0;
    void *temp_s2;
    temp_s2 = (void *)(((signed char *)arg0) + 0x50);
    if (Layout_HasFlags(temp_s2, g_LayoutHidden) == 0) {
        if (((((Layout *)(((signed char *)arg0) + 0x50))->motion) == 0xD) && (Layout_IsMotionStop(temp_s2) != 0)) {
            Layout_SetFlags(temp_s2, g_LayoutHidden);
            var_a0 = 0;
            arg0 = (void *)(((signed char *)arg0) + 0xB0);
            do {
                var_a0 += 1;
                *((int *)(((signed char *)arg0) + 0x34)) =
                    (int)((*((int *)(((signed char *)arg0) + 0x34))) | g_SurfaceHidden);
                arg0 = (void *)(((signed char *)arg0) + 0x50);
            } while (var_a0 < 3U);
        }
        Layout_Update(temp_s2);
    }
}
}
