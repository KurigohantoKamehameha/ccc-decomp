#include "game/layout.h"

#ifdef __cplusplus
extern "C" {
#endif
int Layout_Draw(Layout *);
int EventUI_IsState(int, int *);
extern int EventUI_UpdateOpen_method;
extern int EventUI_UpdateMain_method;
extern int EventUI_UpdateClose_method;

void EventUI_Draw(int arg0)
{
    int temp_s1;

    temp_s1 = arg0 + 0xB0;
    if ((EventUI_IsState(temp_s1, &EventUI_UpdateOpen_method) != 0) ||
        (EventUI_IsState(temp_s1, &EventUI_UpdateMain_method) != 0) ||
        (EventUI_IsState(temp_s1, &EventUI_UpdateClose_method) != 0)) {
        Layout_Draw((Layout *)(arg0 + 0x50));
    }
}

#ifdef __cplusplus
}
#endif
