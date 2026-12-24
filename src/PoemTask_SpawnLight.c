#include "game/poem_task.h"
#include "game/layout.h"

struct R { char a, b, c; unsigned char ok; };
struct T { char p[0x90]; short flags; char q[0xDC - 0x92]; void *updateCallback; void *drawCallback; void *updateArg; void *drawArg; char r[0xF6 - 0xEC]; unsigned short callbackFlags; };

extern char D_089BD5E8[1]; extern unsigned short g_EffectCallbackAfterFlag; extern char EffectFollow_Update[], EffectFollow_Init[];
int Layout_GetFrame(Layout *); struct R Layout_GetPartColorNamed(Layout *, char *); struct T *EffectSystem_Create(int, int);
void PoemTask_SpawnLight(struct PoemTask *o){ if (Layout_GetFrame(((char *)&o->layout)) % 2 == 0) { struct R r; struct T *t; r = Layout_GetPartColorNamed(((char *)&o->layout), D_089BD5E8); if (r.ok && (t = EffectSystem_Create(0x20C8032, 1))) { t->flags |= 0x4000; t->updateCallback = EffectFollow_Update; t->updateArg = o; t->drawCallback = EffectFollow_Init; t->drawArg = o; t->callbackFlags |= g_EffectCallbackAfterFlag; } } }
