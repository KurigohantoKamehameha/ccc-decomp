#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/render_task_funcs.h"

void Event_Draw(int p0)
{
    int r0 = Field_GetScript();
    if (!(r0 == 0)) {
        RenderTask_DrawAll(r0);
    }
    Event_DrawPictures((Event *)p0);
}
