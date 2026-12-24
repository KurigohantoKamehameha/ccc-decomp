#include "game/reizyu.h"
#include "game/layout_funcs.h"
#include "game/reizyu_funcs.h"

void Reizyu_Draw(Reizyu *reizyu)
{
    Layout_Draw(&reizyu->layout);
}
