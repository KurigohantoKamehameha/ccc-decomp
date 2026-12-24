#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/part_id.h"
#include "game/event_ui.h"
extern char s_left[1], s_right[1], s_left2[1], s_right2[1], EventUI_UpdateMain_method[1];
extern void Layout_Setup(Layout *, int, int, int, void *, int);
extern void Layout_SetLayer(Layout *, int);
extern void EventUI_PlayMotion(EventUI *);
extern void EventUI_SetPhase(void *, int);
extern void EventUI_SetParam(void *, EventUIParams *, int);
extern void EventUI_SetState(void *, char *, void *);

static inline int ReadStep(const EventUI *s, EventUIParams *request)
{
    request->finished = s->params.finished;
    request->shown = s->params.shown;
    return s->state.phase;
}

void EventUI_UpdateOpen(EventUI *s)
{
    EventUIParams request;
    switch (ReadStep(s, &request)) {
    case 0: {
        Layout *layout = &s->layout;
        Layout_Setup(layout, 0x438, 0x438, 0x134, 0, 1);
        Layout_SetLayer(layout, s->partImage);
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
        EventUI_PlayMotion(s);
        EventUI_SetPhase(&s->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&s->layout)) {
            EventUIParams next;
            next.finished = s->params.finished;
            int active = 1;
            EventUIParams *out = &next;
            next.shown = active;
            EventUI_SetParam(&s->state, out, active);
            EventUI_SetState(&s->state, EventUI_UpdateMain_method, 0);
        }
        break;
    }
}
