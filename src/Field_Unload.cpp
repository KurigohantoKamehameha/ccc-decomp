#include "game/funcs.h"
extern "C" int FieldScene_Unload(int);
extern "C" int BgField_ReleaseMapPak();

extern "C" void Field_Unload(void)
{
    int r0 = Field_Get();
    if (r0 == 0) {
        return;
    }
    FieldScene_Unload(r0);
    BgField_ReleaseMapPak();
    return;
}
