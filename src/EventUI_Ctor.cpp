#include "game/funcs.h"
#include "game/layout.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *Layout_Init(void *);
void Task_SetPriority(void *, int);
void *EventUIState_Ctor(void *);
extern int g_RootTask;
extern int EventUI_vtable;

void *EventUI_Ctor(EventUI *event)
{
    Task_Ctor(event, 0);
    event->vtable = &EventUI_vtable;
    Layout_Init(((void *)((char *)&event->layout)));
    EventUIState_Ctor(((void *)((char *)&event->state)));
    event->image = 0;
    event->motion = 0;
    event->partImage = 0;
    event->keepMotion = 0;
    Task_AddChild(g_RootTask, (int)(event));
    Task_SetPriority(event, 7);
    return event;
}

#ifdef __cplusplus
}
#endif
