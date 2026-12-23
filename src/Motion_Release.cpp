#include "game/funcs.h"
struct K { int a, b, c, d, e; float f14; };
struct R { K* f0; };
extern "C" void Motion_Release(R* r){ if (r->f0) { File_Free((int)(r->f0)); r->f0 = 0; } }
