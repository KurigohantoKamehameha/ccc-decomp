#include "game/layout.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/event_ui_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
void *EventUIState_Ctor(void *);

void *EventUI_Ctor(EventUI *event)
{
    Task_Ctor((Task *)event, 0);
    event->vtable = &EventUI_vtable;
    Layout_Init((Layout *)(void *)((char *)&event->layout));
    EventUIState_Ctor(((void *)((char *)&event->state)));
    event->image = 0;
    event->motion = 0;
    event->partImage = 0;
    event->keepMotion = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)event);
    Task_SetPriority((Task *)event, 7);
    return event;
}

#ifdef __cplusplus
}
#endif
