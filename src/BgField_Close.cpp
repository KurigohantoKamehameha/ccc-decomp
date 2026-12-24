#include "game/funcs.h"
extern "C" int BgField_Unload(int);
extern "C" int FieldUi_Disable(int);

extern "C" void BgField_Close(void)
{
    int r0 = BgField_Get();
    if (!(r0 == 0)) {
        BgField_Unload(r0);
    }
    FieldUi_Disable(0x1);
}
