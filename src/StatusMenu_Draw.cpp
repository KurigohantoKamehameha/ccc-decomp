#include "game/screen_state.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/status_menu_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc StatusMenu_UpdateMain_method;
extern const ScreenStateFunc StatusMenu_UpdateOpen_method;
extern const ScreenStateFunc StatusMenu_UpdateClose_method;

void StatusMenu_Draw(int menu)
{
    int temp_s1;

    Layout_Draw((Layout *)(menu + 0x50));
    temp_s1 = menu + 0xF8C;
    if ((StatusMenu_IsState((ScreenState *)temp_s1, StatusMenu_UpdateOpen_method) != 0) ||
        (StatusMenu_IsState((ScreenState *)temp_s1, StatusMenu_UpdateMain_method) != 0) ||
        (StatusMenu_IsState((ScreenState *)temp_s1, StatusMenu_UpdateClose_method) != 0)) {
        StatusMenu_DrawProfile((StatusMenu *)menu);
        StatusMenu_DrawServantProfile((void *)menu);
        StatusMenu_DrawExtraProfile((StatusMenu *)menu);
        StatusMenu_DrawPlayerPanel((StatusMenuPanel *)(menu + 0xB0));
        StatusMenu_DrawServantPanel((Board *)(menu + 0x360));
        StatusMenu_DrawExtraPanel((void *)(menu + 0xB10));
    }
}

#ifdef __cplusplus
}
#endif
