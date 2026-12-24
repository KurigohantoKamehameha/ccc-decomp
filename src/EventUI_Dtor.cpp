#include "game/layout.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/event_ui_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/event_ui_globals.h"

void EventUI_Dtor(EventUI *event, int f)
{
    if (event) {
        event->vtable = EventUI_vtable;
        EventUIState_Dtor(((char *)&event->state), 2);
        Layout_Delete(&event->layout, 2);
        Task_Dtor((Task *)event, 0);
        if (f & 1)
            Mem_Free(event);
    }
}
