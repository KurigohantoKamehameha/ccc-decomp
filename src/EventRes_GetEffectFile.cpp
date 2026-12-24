#include "game/event_res_funcs.h"

extern "C" {
extern int EventRes_GetEffectFile(int p0, int p1)
{
    unsigned long new_var3;
    int new_var;
    int new_var2;
    new_var = p0;
    if ((p1 < 15) == 0) {
        return 0;
    }
    new_var2 = new_var;
    new_var3 = p1 + p1;
    return (new_var2 + ((p1 + new_var3) << 2)) + 9632;
}
}
