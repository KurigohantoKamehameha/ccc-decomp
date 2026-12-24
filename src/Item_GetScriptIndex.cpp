#include "game/item_funcs.h"

extern "C" {
extern int Item_GetScriptIndex(unsigned int p0, int p1)
{
    int new_var;
    new_var = p0 + p0;
    return ((p0 + new_var) + (p0 + new_var)) + p1;
}
}
