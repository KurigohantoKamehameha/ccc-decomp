#include "game/funcs.h"
#include "game/motion.h"
struct K { int a, b, c, d, e; float f14; };

extern "C" void Motion_Release(Motion* r){ if (r->data) { File_Free((int)(r->data)); r->data = 0; } }
