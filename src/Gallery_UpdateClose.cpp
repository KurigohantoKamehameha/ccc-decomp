#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/gallery_screen.h"
#include "game/state_prop.h"

extern "C" MethodPtr Gallery_Unload_method;
extern "C" void Gallery_SetPhase(void *, int);
extern "C" void Gallery_SetState(void *, const MethodPtr *, bool);

extern "C" void Gallery_UpdateClose(struct GalleryScreen *screen)
{
    switch (screen->state.phase) {
    case 0:
        Layout_PlayMotion(&screen->layout, 2, 1, 0);
        Gallery_SetPhase(((char *)&screen->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&screen->layout))
            Gallery_SetState(((char *)&screen->state), &Gallery_Unload_method, false);
        break;
    }
}
