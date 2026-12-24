#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/gallery_screen.h"
struct PMF { short d; short i; void *f; };

extern "C" struct PMF Gallery_Unload_method;
extern "C" void Gallery_SetPhase(void *, int);
extern "C" void Gallery_SetState(void *, const struct PMF *, bool);
extern "C" void Gallery_UpdateClose(struct GalleryScreen *s){ switch (s->state.phase) { case 0: Layout_PlayMotion(&s->layout, 2, 1, 0); Gallery_SetPhase(((char *)&s->state), 1); break; case 1: if (Layout_IsMotionStop(&s->layout)) Gallery_SetState(((char *)&s->state), &Gallery_Unload_method, false); break; } }
