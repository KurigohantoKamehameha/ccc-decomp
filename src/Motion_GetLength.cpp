#include "game/motion.h"

struct K { int a, b, c, d, e; float f14; };

extern "C" float Motion_GetLength(Motion* r){ if (!((K *)r->data)) return 0.0f; return ((K *)r->data)->f14; }
