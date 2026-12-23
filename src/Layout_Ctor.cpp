#include "game/layout.h"

extern "C" void Layout_Init(Layout *, int, int, int);
extern "C" void* Layout_Ctor(Layout *p, int b, int c, int d){ Layout_Init(p, b, c, d); return p; }
