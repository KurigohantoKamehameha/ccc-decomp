#include "game/bg_field_funcs.h"

void BgField_Open(int a)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_Load((BgFieldView *)p, a);
}
