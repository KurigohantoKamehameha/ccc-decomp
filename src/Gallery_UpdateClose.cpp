#include "game/screen_state.h"
#include "game/layout.h"
#include "game/gallery_screen.h"
#include "game/state_prop.h"
#include "game/gallery_funcs.h"
#include "game/layout_funcs.h"

extern "C" const ScreenStateFunc Gallery_Unload_method;

void Gallery_UpdateClose(GalleryScreen *screen)
{
    switch (screen->state.phase) {
    case 0:
        Layout_PlayMotion(&screen->layout, 2, 1, 0);
        Gallery_SetPhase(&screen->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&screen->layout))
            Gallery_SetState(&screen->state, Gallery_Unload_method, false);
        break;
    }
}
