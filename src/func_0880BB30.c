#include "game/actor.h"

void sceGuFog(float, float, unsigned int); void func_0899699C(int); void func_088FE990(void *, float, float, unsigned int); void func_088FDA90(void *, int);
void func_0880BB30(struct Actor *o){ float n = 0.0f, f = 1000.0f; unsigned int c = 0xFFFFFF; if (o->overlayState > 0) { sceGuFog(n, f, c); func_0899699C(7); func_088FE990(((char *)&o->resource), n, f, c); func_088FDA90(((char *)&o->resource), 0x10000); } }
