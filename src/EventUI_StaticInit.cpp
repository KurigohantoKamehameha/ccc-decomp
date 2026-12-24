#include "game/event_ui_funcs.h"
#include "game/text_globals.h"

extern "C" {
extern int g_EventUITextSize;

void EventUI_StaticInit(void)
{
    int *new_var;
    new_var = &g_EventUITextSize;
    *((float *)(((signed char *)(&g_EventUITextSize)) + 0)) = (float)g_DefaultTextSize;
    *((float *)(((signed char *)new_var) + 4)) = (float)g_DefaultTextSize;
}
}
