#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/event_ui_globals.h"
#include "game/event_ui_state_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/state_of.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/text_globals.h"

extern "C" {
extern StateOf<EventUIParams> *EventUIState_Ctor(StateOf<EventUIParams> *s);
extern int g_EventUITextSize;
extern ScreenStateFunc D_089B533C;
extern const ScreenStateFunc EventUI_UpdateOpen_method, EventUI_UpdateMain_method, EventUI_UpdateClose_method,
    EventUI_Unload_method, EventUI_Finish_method, EventUI_UpdateLoading_method;
}

bool EventUI_Create(void)
{
    if (!g_EventUI) {
        struct EventUI *r = 0;
        struct EventUI *p = (struct EventUI *)Mem_New(0xE0);
        if (p) {
            EventUI_Ctor(p);
            r = p;
        }
        g_EventUI = r;
    }
    return g_EventUI != 0;
}

void EventUI_Open(int p0, int p1)
{
    if (g_EventUI == 0) {
        return;
    }
    EventUI_StartOpen((EventUI *)g_EventUI, p0, p1, p1);
}

void EventUI_Close(void)
{
    if (g_EventUI)
        EventUI_StartClose((EventUI *)g_EventUI);
}

int EventUI_IsFinished(void)
{
    if (g_EventUI)
        return EventUI_GetFinished((EventUI *)g_EventUI);
    return 0;
}

int EventUI_IsReady(void)
{
    if (g_EventUI)
        return EventUI_GetReady((int)g_EventUI);
    return 0;
}

int EventUI_Get(void)
{
    return (int)g_EventUI;
}

void EventUI_Update(int p0)
{
    EventUI_CallState((const void *)(p0 + 176), (void *)p0);
    Layout_Update((Layout *)(p0 + 80));
}

void EventUI_Draw(int arg0)
{
    int temp_s1;

    temp_s1 = arg0 + 0xB0;
    if ((EventUI_IsState((ScreenState *)temp_s1, EventUI_UpdateOpen_method) != 0) ||
        (EventUI_IsState((ScreenState *)temp_s1, EventUI_UpdateMain_method) != 0) ||
        (EventUI_IsState((ScreenState *)temp_s1, EventUI_UpdateClose_method) != 0)) {
        Layout_Draw((Layout *)(arg0 + 0x50));
    }
}

void EventUI_SetMotion(EventUI *event, int motion, int p2)
{
    event->motion = motion;
    event->keepMotion = (p2 & 0xFF);
    EventUI_PlayMotion(event);
}

int EventUI_IsMotionDone(EventUI *event)
{
    return Layout_IsMotionStop(&event->layout);
}

void *EventUI_Ctor(EventUI *event)
{
    Task_Ctor((Task *)event, 0);
    event->vtable = &EventUI_vtable;
    Layout_Init((Layout *)(void *)((char *)&event->layout));
    EventUIState_Ctor((StateOf<EventUIParams> *)(void *)((char *)&event->state));
    event->image = 0;
    event->motion = 0;
    event->partImage = 0;
    event->keepMotion = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)event);
    Task_SetPriority((Task *)event, 7);
    return event;
}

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

extern char s_interface_event_event_01_dat[1];
extern char s_interface_event_event01_mob[1];
extern const ScreenStateFunc EventUI_Unload_method;
extern const ScreenStateFunc EventUI_UpdateOpen_method;

void EventUI_UpdateLoading(EventUI *event)
{
    switch (event->state.phase) {
    case 0: {
        int loaded = (int)LayoutRes_Load(s_interface_event_event_01_dat, 0x438, (void *)1);
        void *seq = ((char *)&event->state);
        if (!loaded || !ResTable_Add(s_interface_event_event01_mob, 0x438)) {
            EventUI_SetState((ScreenState *)seq, EventUI_Unload_method, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x438)) {
            EventUI_SetPhase((ScreenState *)seq, 1);
            break;
        }
        EventUI_SetState((ScreenState *)seq, EventUI_Unload_method, 0);
        return;
    }
    case 1:
        EventUI_SetState(&event->state, EventUI_UpdateOpen_method, 0);
        break;
    }
}

void EventUI_UpdateMain(void)
{
}

void EventUI_UpdateClose(EventUI *event)
{
    if (!(event->state.phase != 0)) {
        EventUI_SetState(&event->state, EventUI_Unload_method, 0);
    }
}

void EventUI_Unload(EventUI *event)
{
    Layout_Release((Layout *)(void *)(((char *)&event->layout)));
    ResTable_Remove(0x438);
    LayoutRes_Unload(0x438);
    EventUI_SetState(&event->state, EventUI_Finish_method, 0);
}

struct V {
    bool f;
    unsigned char v;
};

void EventUI_Finish(EventUI *event)
{
    struct V t;
    t.v = event->params.shown;
    t.f = true;
    EventUI_SetParam(((char *)&event->state), (const EventUIParams *)&t);
}

typedef struct B2 {
    unsigned char a, b;
} B2;

void EventUI_StartOpen(EventUI *event, int image, int partImage, int arg3)
{
    B2 t;
    event->image = image;
    if (event->image < 0)
        event->image = 0;
    event->partImage = partImage;
    t.a = 0;
    t.b = 0;
    EventUI_SetParam(((char *)&event->state), (const EventUIParams *)&t);
    EventUI_SetState(&event->state, EventUI_UpdateLoading_method, 0);
}

void EventUI_StartClose(EventUI *event)
{
    int result = EventUI_IsState(&event->state, EventUI_UpdateMain_method);
    if (result == 0) {
        return;
    }
    EventUI_SetState(&event->state, EventUI_UpdateClose_method, 0);
}

int EventUI_GetFinished(EventUI *event)
{
    unsigned char *new_var;
    new_var = (unsigned char *)((char *)&event->params);
    return (int)(*new_var);
}

int EventUI_GetReady(int arg0)
{
    int new_var;
    new_var = arg0 + 0xC4;
    return (int)(*((unsigned char *)(((signed char *)new_var) + 1)));
}

void EventUI_PlayMotion(EventUI *event)
{
    if (!(event->keepMotion != 0)) {
        Layout_PlayMotion(&event->layout, event->motion, 1, 0);
        return;
    }
    Layout_TryPlayMotion(&event->layout, event->motion, 1, 0);
}

void EventUI_StaticInit(void)
{
    int *new_var;
    new_var = &g_EventUITextSize;
    *((float *)(((signed char *)(&g_EventUITextSize)) + 0)) = (float)g_DefaultTextSize;
    *((float *)(((signed char *)new_var) + 4)) = (float)g_DefaultTextSize;
}

extern "C" {
extern StateOf<EventUIParams> *EventUIState_Ctor(StateOf<EventUIParams> *s)
{
    s->state.current = D_089B533C;
    s->state.previous = D_089B533C;
    s->state.phase = 0;
    s->params.finished = 0;
    s->params.shown = 0;
    return s;
}
}

void EventUIState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void EventUI_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}

void EventUI_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

extern void EventUI_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    EventUI_SetStateRef(state, &copy, force);
}

void EventUI_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void EventUI_SetParam(void *state, const EventUIParams *eventUIParams)
{
    if (*eventUIParams != ((StateOf<EventUIParams> *)state)->params) {
        EventUIParams *params = &((StateOf<EventUIParams> *)state)->params;
        signed char finished = eventUIParams->finished;
        signed char shown = eventUIParams->shown;
        params->finished = finished;
        params->shown = shown;
    }
}

bool EventUI_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool EventUI_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return EventUI_StateRefEquals(state, &copy);
}
