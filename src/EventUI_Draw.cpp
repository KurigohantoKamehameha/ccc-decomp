#include "game/screen_state.h"
#include "game/layout.h"
#include "game/event_ui_funcs.h"
#include "game/layout_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc EventUI_UpdateOpen_method;
extern const ScreenStateFunc EventUI_UpdateMain_method;
extern const ScreenStateFunc EventUI_UpdateClose_method;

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

#ifdef __cplusplus
}
#endif
