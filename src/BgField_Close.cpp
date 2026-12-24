#include "game/funcs.h"
extern "C" int BgField_Unload(int);
extern "C" int FieldUi_Disable(int);

extern "C" int BgField_Close(void)
{
    int r0 = BgField_Get();
    if (!(r0 == 0)) {
        BgField_Unload(r0);
    }
    int r2 = FieldUi_Disable(0x1);
    return r2;
}
