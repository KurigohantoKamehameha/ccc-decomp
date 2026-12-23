#include "game/layout_funcs.h"

extern "C" int func_088B6C50(Layout *l, int motion)
{
    if (motion == l->motion)
        return func_088B6C24(l);
    return 0;
}
