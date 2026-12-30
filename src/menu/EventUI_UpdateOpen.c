#include "game/unsized.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/part_id.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/layout_funcs.h"
extern char s_left[UNSIZED], s_right[UNSIZED], s_left2[UNSIZED], s_right2[UNSIZED];
extern const ScreenStateFunc EventUI_UpdateMain_method;

static inline int ReadStep(const EventUI *eventUI, EventUIParams *request)
{
    request->finished = eventUI->params.finished;
    request->shown = eventUI->params.shown;
    return eventUI->state.phase;
}

void EventUI_UpdateOpen(EventUI *eventUI)
{
    EventUIParams request;
    switch (ReadStep(eventUI, &request)) {
    case 0: {
        Layout *layout = &eventUI->layout;
        Layout_Setup(layout, 0x438, 0x438, 0x134, 0, 1);
        Layout_SetLayer(layout, eventUI->partImage);
        PartId entries[4];
        entries[0].name = s_left;
        entries[0].id = 0x134000C;
        entries[1].name = s_right;
        entries[1].id = 0x134000C;
        entries[2].name = s_left2;
        entries[2].id = 0x134000C;
        entries[3].name = s_right2;
        entries[3].id = 0x134000C;
        unsigned int i = 0;
        do {
            Layout_SetPartNamed(layout, entries[i].name, entries[i].id);
            ++i;
        } while (i < 4);
        EventUI_PlayMotion(eventUI);
        EventUI_SetPhase(&eventUI->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&eventUI->layout)) {
            EventUIParams next;
            next.finished = eventUI->params.finished;
            int active = 1;
            EventUIParams *out = &next;
            next.shown = active;
            EventUI_SetParam(&eventUI->state, out);
            EventUI_SetState(&eventUI->state, EventUI_UpdateMain_method, 0);
        }
        break;
    }
}
