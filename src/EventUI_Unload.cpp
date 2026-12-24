#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
extern "C" char EventUI_Finish_method[];
extern "C" int EventUI_SetState(void *, void *, int);

int EventUI_Unload(EventUI *event)
{
    Layout_Release((Layout *)(void *)(((char *)&event->layout)));
    ResTable_Remove(0x438);
    LayoutRes_Unload(0x438);
    int result = EventUI_SetState(((char *)&event->state), (&EventUI_Finish_method), 0);
    return result;
}
