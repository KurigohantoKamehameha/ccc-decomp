extern "C" {
int Model_ShowMesh(int, void *, int);
}
#include "game/actor.h"
extern "C" char s_cheekShape[];
extern "C" int Actor_ShowCheek(Actor *p0, int p1){ int r0 = Model_ShowMesh(((int)&p0->resource), (&s_cheekShape), ((p1 != 0) & 0xFF)); return r0; }
