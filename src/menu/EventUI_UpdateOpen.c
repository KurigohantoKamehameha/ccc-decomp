#include "game/screen_state.h"
#include "game/layout.h"
#include "game/part_id.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/layout_funcs.h"
extern char s_left[1], s_right[1], s_left2[1], s_right2[1];
extern const ScreenStateFunc EventUI_UpdateMain_method;

static inline int ReadStep(const EventUI *ui, EventUIParams *request)
{
    request->finished = ui->params.finished;
    request->shown = ui->params.shown;
    return ui->state.phase;
}

void EventUI_UpdateOpen(EventUI *ui)
{
    EventUIParams request;
    switch (ReadStep(ui, &request)) {
    case 0: {
        Layout *layout = &ui->layout;
        Layout_Setup(layout, 0x438, 0x438, 0x134, 0, 1);
        Layout_SetLayer(layout, ui->partImage);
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
        EventUI_PlayMotion(ui);
        EventUI_SetPhase(&ui->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&ui->layout)) {
            EventUIParams next;
            next.finished = ui->params.finished;
            int active = 1;
            EventUIParams *out = &next;
            next.shown = active;
            EventUI_SetParam(&ui->state, out);
            EventUI_SetState(&ui->state, EventUI_UpdateMain_method, 0);
        }
        break;
    }
}
