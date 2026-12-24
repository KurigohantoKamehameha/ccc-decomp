#include "game/layout.h"

extern "C" int Layout_Update(Layout *, int, int, int);

extern "C" void MainMenu_UpdateLayout(Layout *layout, int b, int c, int d)
{
    Layout_Update(layout, b, c, d);
}
