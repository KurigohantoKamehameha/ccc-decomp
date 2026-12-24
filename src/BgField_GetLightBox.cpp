#include "game/bg_field_funcs.h"

struct S {
    char pad[0xA0];
    int v;
};

int BgField_GetLightBox(void)
{
    S *p = (S *)BgField_Get();
    if (!p)
        return 0;
    return p->v;
}
