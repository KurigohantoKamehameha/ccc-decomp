#include "game/screen_state.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
extern char s_interface_event_event_01_dat[1], s_interface_event_event01_mob[1];
extern const ScreenStateFunc EventUI_Unload_method;
extern const ScreenStateFunc EventUI_UpdateOpen_method;

void EventUI_UpdateLoading(EventUI *event)
{
    switch (event->state.phase) {
    case 0: {
        int loaded = LayoutRes_Load(s_interface_event_event_01_dat, 0x438, 1);
        void *seq = ((char *)&event->state);
        if (!loaded || !ResTable_Add(s_interface_event_event01_mob, 0x438)) {
            EventUI_SetState(seq, EventUI_Unload_method, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x438)) {
            EventUI_SetPhase(seq, 1);
            break;
        }
        EventUI_SetState(seq, EventUI_Unload_method, 0);
        return;
    }
    case 1:
        EventUI_SetState(((char *)&event->state), EventUI_UpdateOpen_method, 0);
        break;
    }
}
