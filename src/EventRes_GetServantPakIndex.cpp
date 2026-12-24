#include "game/event_res_funcs.h"

int EventRes_GetServantPakIndex(void *t, int x)
{
    return (x - 25) % 5;
}
