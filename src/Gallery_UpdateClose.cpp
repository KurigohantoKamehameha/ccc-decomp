#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
struct PMF { short d; short i; void *f; };
struct S { char pad[0x50]; Layout m50; char padB0[0x50]; char m100[0x10]; int st; };
extern "C" struct PMF Gallery_Unload_method;
extern "C" void Gallery_SetPhase(void *, int);
extern "C" void Gallery_SetState(void *, const struct PMF *, bool);
extern "C" void Gallery_UpdateClose(struct S *s){ switch (s->st) { case 0: Layout_PlayMotion(&s->m50, 2, 1, 0); Gallery_SetPhase(s->m100, 1); break; case 1: if (Layout_IsMotionStop(&s->m50)) Gallery_SetState(s->m100, &Gallery_Unload_method, false); break; } }
