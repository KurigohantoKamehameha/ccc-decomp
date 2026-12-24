#include "game/event_res_funcs.h"

extern "C" {
extern int EventRes_GetModel(int p0, int p1)
{
    int new_var;
    if ((p1 < 10) == 0) {
        return 0;
    }
    return (p0 + ((p1 + (new_var = p1 + p1)) << 2)) + 9812;
}
}
