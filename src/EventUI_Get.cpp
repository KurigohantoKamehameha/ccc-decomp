#include "game/event_ui_funcs.h"

extern "C" int g_EventUI;

int EventUI_Get(void)
{
    return g_EventUI;
}
