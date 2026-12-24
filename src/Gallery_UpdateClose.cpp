#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/gallery_screen.h"
struct PMF { short d; short i; void *f; };

extern "C" struct PMF Gallery_Unload_method;
extern "C" void Gallery_SetPhase(void *, int);
extern "C" void Gallery_SetState(void *, const struct PMF *, bool);
extern "C" void Gallery_UpdateClose(struct GalleryScreen *screen)
{
    switch (screen->state.phase) {
    case 0:
        Layout_PlayMotion(&screen->layout, 2, 1, 0);
        Gallery_SetPhase(((char *)&screen->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&screen->layout)) Gallery_SetState(((char *)&screen->state), &Gallery_Unload_method, false);
        break;
    }
}
