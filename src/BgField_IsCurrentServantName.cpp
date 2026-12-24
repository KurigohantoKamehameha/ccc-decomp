#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

int BgField_IsCurrentServantName(void)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return 0;
    }
    int r1 = Field_IsServantName((void *)r0);
    return r1;
}
