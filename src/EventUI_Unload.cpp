#include "game/funcs.h"
#include "game/event_ui.h"
extern "C" char EventUI_Finish_method[];
extern "C" int ResTable_Remove(int);
extern "C" int EventUI_SetState(void *, void *, int);

extern "C" int EventUI_Unload(EventUI *event)
{
    Layout_Release((void *)(((char *)&event->layout)));
    ResTable_Remove(0x438);
    LayoutRes_Unload(0x438);
    int result = EventUI_SetState(((char *)&event->state), (&EventUI_Finish_method), 0);
    return result;
}
