#include "game/layout.h"

extern "C" int Layout_Update(Layout *, int, int, int);
extern "C" int MainMenu_UpdateLayout(Layout *a, int b, int c, int d){ return Layout_Update(a, b, c, d); }
