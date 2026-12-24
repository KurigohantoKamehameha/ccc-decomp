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

void StatusMenu_Draw(int arg0)
{
    int temp_s1;

    Layout_Draw((Layout *)(arg0 + 0x50));
    temp_s1 = arg0 + 0xF8C;
    if ((StatusMenu_IsState(temp_s1, &StatusMenu_UpdateOpen_method) != 0) || (StatusMenu_IsState(temp_s1, &StatusMenu_UpdateMain_method) != 0) || (StatusMenu_IsState(temp_s1, &StatusMenu_UpdateClose_method) != 0)) {
        StatusMenu_DrawProfile(arg0);
        StatusMenu_DrawServantProfile(arg0);
        StatusMenu_DrawExtraProfile(arg0);
        StatusMenu_DrawPlayerPanel(arg0 + 0xB0);
        StatusMenu_DrawServantPanel(arg0 + 0x360);
        StatusMenu_DrawExtraPanel(arg0 + 0xB10);
    }
}

#ifdef __cplusplus
}
#endif
