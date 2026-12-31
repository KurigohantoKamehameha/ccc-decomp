#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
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
extern Vec2 g_EventUITextSize;
extern ScreenStateFunc EventUI_NoState_method;
extern const ScreenStateFunc EventUI_UpdateOpen_method, EventUI_UpdateMain_method, EventUI_UpdateClose_method,
    EventUI_Unload_method, EventUI_Finish_method, EventUI_UpdateLoading_method;
}

bool EventUI_Create(void)
{
    if (!g_EventUI) {
        struct EventUI *ui = 0;
        struct EventUI *created = (struct EventUI *)Mem_New(0xE0);
        if (created) {
            EventUI_Ctor(created);
            ui = created;
        }
        g_EventUI = ui;
    }
    return g_EventUI != 0;
}

void EventUI_Open(int text, int mode)
{
    if (g_EventUI == 0) {
        return;
    }
    EventUI_StartOpen(g_EventUI, text, mode, mode);
}

void EventUI_Close(void)
{
    if (g_EventUI)
        EventUI_StartClose(g_EventUI);
}

int EventUI_IsFinished(void)
{
    if (g_EventUI)
        return EventUI_GetFinished(g_EventUI);
    return 0;
}

int EventUI_IsReady(void)
{
    if (g_EventUI)
        return EventUI_GetReady(g_EventUI);
    return 0;
}

Addr EventUI_Get(void)
{
    return (Addr)g_EventUI;
}

void EventUI_Update(Addr eventUi)
{
    EventUI_CallState((const void *)(eventUi + 176), (void *)eventUi);
    Layout_Update((Layout *)(eventUi + 80));
}

void EventUI_Draw(EventUI *eventUI)
{
    ScreenState *state = &eventUI->state;
    if (EventUI_IsState(state, EventUI_UpdateOpen_method) || EventUI_IsState(state, EventUI_UpdateMain_method) ||
        EventUI_IsState(state, EventUI_UpdateClose_method))
        Layout_Draw(&eventUI->layout);
}

void EventUI_SetMotion(EventUI *event, int motion, int keepMotion)
{
    event->motion = motion;
    event->keepMotion = (keepMotion & 0xFF);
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
    Layout_Init(&event->layout);
    EventUIState_Ctor((StateOf<EventUIParams> *)(&event->state));
    event->image = 0;
    event->motion = 0;
    event->partImage = 0;
    event->keepMotion = 0;
    Task_AddChild(g_RootTask, (Task *)event);
    Task_SetPriority((Task *)event, 7);
    return event;
}

void EventUI_Dtor(EventUI *event, int flags)
{
    if (event) {
        event->vtable = EventUI_vtable;
        EventUIState_Dtor(&event->state, 2);
        Layout_Delete(&event->layout, 2);
        Task_Dtor((Task *)event, 0);
        if (flags & 1)
            Mem_Free(event);
    }
}

extern char s_interface_event_event_01_dat[UNSIZED];
extern char s_interface_event_event01_mob[UNSIZED];
extern const ScreenStateFunc EventUI_Unload_method;
extern const ScreenStateFunc EventUI_UpdateOpen_method;

void EventUI_UpdateLoading(EventUI *event)
{
    switch (event->state.phase) {
    case 0: {
        Addr loaded = (Addr)LayoutRes_Load(s_interface_event_event_01_dat, 0x438, (int)1);
        void *state = &event->state;
        if (!loaded || !ResTable_Add(s_interface_event_event01_mob, 0x438)) {
            EventUI_SetState((ScreenState *)state, EventUI_Unload_method, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x438)) {
            EventUI_SetPhase((ScreenState *)state, 1);
            break;
        }
        EventUI_SetState((ScreenState *)state, EventUI_Unload_method, 0);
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
    Layout_Release(&event->layout);
    ResTable_Remove(0x438);
    LayoutRes_Unload(0x438);
    EventUI_SetState(&event->state, EventUI_Finish_method, 0);
}

void EventUI_Finish(EventUI *event)
{
    struct EventUIParams next;
    next.shown.v = event->params.shown;
    next.finished = true;
    EventUI_SetParam(&event->state, &next);
}

void EventUI_StartOpen(EventUI *event, int image, int partImage, int unused)
{
    EventUIParams next;
    event->image = image;
    if (event->image < 0)
        event->image = 0;
    event->partImage = partImage;
    next.finished = 0;
    next.shown.v = 0;
    EventUI_SetParam(&event->state, &next);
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
    unsigned char *params;
    params = (unsigned char *)&event->params;
    return (int)(*params);
}

int EventUI_GetReady(EventUI *eventUI)
{
    EventUIParams *params = &eventUI->params;
    return ((unsigned char *)params)[1];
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
    g_EventUITextSize.x = g_DefaultTextSize;
    g_EventUITextSize.y = g_DefaultTextSize;
}

extern "C" {
StateOf<EventUIParams> *EventUIState_Ctor(StateOf<EventUIParams> *owner)
{
    owner->state.current = EventUI_NoState_method;
    owner->state.previous = EventUI_NoState_method;
    owner->state.phase = 0;
    owner->params.finished = 0;
    owner->params.shown = 0;
    return owner;
}
}

void EventUIState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void EventUI_CallState(const void *state, void *eventUi)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)eventUi), state);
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

void EventUI_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    EventUI_SetStateRef(state, &copy, force);
}

void EventUI_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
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
