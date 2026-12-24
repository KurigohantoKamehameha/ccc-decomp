#include "game/event_ui_funcs.h"

extern "C" {
int EventUI_GetReady(int arg0)
{
    int new_var;
    new_var = arg0 + 0xC4;
    return (int)(*((unsigned char *)(((signed char *)new_var) + 1)));
}
}
