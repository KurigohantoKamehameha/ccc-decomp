#include "game/layout.h"
#include "game/area_title.h"
extern "C" void Layout_Draw(Layout *);

extern "C" void AreaTitle_Draw(AreaTitle *areaTitle)
{
    Layout_Draw(&areaTitle->layout);
}
