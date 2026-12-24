#include "game/funcs.h"
#include "game/layout.h"
#include "game/event_ui.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void * Layout_Init(void *);
void Task_SetPriority(void *, int);
void * EventUIState_Ctor(void *);
extern s32 g_TaskList;
extern M2C_UNK EventUI_vtable;

void *EventUI_Ctor(EventUI *event)
{
    List_Init(event, 0);
    event->vtable = &EventUI_vtable;
    Layout_Init(((void *)((char *)&event->layout)));
    EventUIState_Ctor(((void *)((char *)&event->state)));
    event->image = 0;
    event->motion = 0;
    event->partImage = 0;
    event->keepMotion = 0;
    List_PushBack(g_TaskList, (int)(event));
    Task_SetPriority(event, 7);
    return event;
}

#ifdef __cplusplus
}
#endif
