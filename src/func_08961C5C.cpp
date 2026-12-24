#include "game/bg_field.h"

extern "C" BgField* BgField_Get(int, int, int, int);
extern "C" void* func_08961C5C(int a, int b, int c, int d){ BgField* p = BgField_Get(a, b, c, d); if (!p) return 0; return ((char *)&p->poisonRate); }
