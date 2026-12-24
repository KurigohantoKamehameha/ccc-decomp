#include "game/bg_field_funcs.h"

extern "C" void BgField_Load(void *, int);

void BgField_Open(int a)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_Load(p, a);
}
