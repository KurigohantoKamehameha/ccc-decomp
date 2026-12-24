#include "game/poem.h"
#include "game/layout.h"

struct R { char a, b, c; unsigned char ok; };
struct T { char p[0x90]; short flags; char q[0xDC - 0x92]; void *updateCallback; void *drawCallback; void *updateArg; void *drawArg; char r[0xF6 - 0xEC]; unsigned short callbackFlags; };

extern char D_089BD554[1]; extern unsigned short g_EffectCallbackAfterFlag; extern char EffectFollow_Update[], EffectFollow_Init[];
int Layout_GetFrame(Layout *); struct R Layout_GetPartColorNamed(Layout *, char *); struct T *EffectSystem_Create(int, int);
void Poem_UpdateLight(struct Poem *o){ if (Layout_GetFrame(&o->poem) % 5 == 0) { struct R r; struct T *t; r = Layout_GetPartColorNamed(&o->poem, D_089BD554); if (r.ok && (t = EffectSystem_Create(0x2032230, 1))) { t->flags |= 0x4000; t->updateCallback = EffectFollow_Update; t->updateArg = o; t->drawCallback = EffectFollow_Init; t->drawArg = o; t->callbackFlags |= g_EffectCallbackAfterFlag; } } }
