#include "game/layout.h"

#ifdef __cplusplus
extern "C" {
#endif
int StatusMenu_DrawPlayerPanel(int);
int StatusMenu_DrawServantPanel(int);
int StatusMenu_DrawExtraPanel(int);
int StatusMenu_DrawProfile(int);
int StatusMenu_DrawServantProfile(int);
int StatusMenu_DrawExtraProfile(int);
int Layout_Draw(Layout *);
int StatusMenu_IsState(int, int *);
extern int StatusMenu_UpdateMain_method;
extern int StatusMenu_UpdateOpen_method;
extern int StatusMenu_UpdateClose_method;

void StatusMenu_Draw(int menu)
{
    int temp_s1;

    Layout_Draw((Layout *)(menu + 0x50));
    temp_s1 = menu + 0xF8C;
    if ((StatusMenu_IsState(temp_s1, &StatusMenu_UpdateOpen_method) != 0) ||
        (StatusMenu_IsState(temp_s1, &StatusMenu_UpdateMain_method) != 0) ||
        (StatusMenu_IsState(temp_s1, &StatusMenu_UpdateClose_method) != 0)) {
        StatusMenu_DrawProfile(menu);
        StatusMenu_DrawServantProfile(menu);
        StatusMenu_DrawExtraProfile(menu);
        StatusMenu_DrawPlayerPanel(menu + 0xB0);
        StatusMenu_DrawServantPanel(menu + 0x360);
        StatusMenu_DrawExtraPanel(menu + 0xB10);
    }
}

#ifdef __cplusplus
}
#endif
