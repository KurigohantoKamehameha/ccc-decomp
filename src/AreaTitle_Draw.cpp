#include "game/layout.h"
#include "game/area_title.h"
#include "game/area_title_funcs.h"
#include "game/layout_funcs.h"

void AreaTitle_Draw(AreaTitle *areaTitle)
{
    Layout_Draw(&areaTitle->layout);
}
