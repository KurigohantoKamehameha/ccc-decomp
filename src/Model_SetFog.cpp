#include "game/model.h"

struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; E60* f14; };
struct E24 { int a, b, c; void* fC; int d, e; };

extern "C" void Model_SetFog(Model* o, float a, float b, int c){ o->fogNear = a; o->fogFar = b; o->fogColor = c; }
