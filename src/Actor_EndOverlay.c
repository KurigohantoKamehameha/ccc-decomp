#include "game/actor.h"

void sceGuFog(float, float, unsigned int); void func_0899699C(int); void Model_SetFog(void *, float, float, unsigned int); void Model_ClearFlags(void *, int);
void Actor_EndOverlay(struct Actor *o){ float n = 0.0f, f = 1000.0f; unsigned int c = 0xFFFFFF; if (o->overlayState > 0) { sceGuFog(n, f, c); func_0899699C(7); Model_SetFog(((char *)&o->resource), n, f, c); Model_ClearFlags(((char *)&o->resource), 0x10000); } }
