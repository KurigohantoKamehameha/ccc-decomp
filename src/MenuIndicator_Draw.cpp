#include "game/layout.h"

extern "C" int Layout_Draw(Layout *, int, int, int);
extern "C" int MenuIndicator_Draw(Layout *a, int b, int c, int d){ return Layout_Draw(a, b, c, d); }
