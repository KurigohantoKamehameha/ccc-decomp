#include "game/reizyu.h"
#include "game/layout_funcs.h"
#include "game/reizyu_leo_funcs.h"

void ReizyuLeo_Draw(ReizyuLeo *leo)
{
    Layout_Draw(&leo->layout);
}
