#include "game/funcs.h"
#include "game/protos.h"
#include "game/bg_field.h"
extern "C" int BgField_DrawAnimatedParts(int);

extern "C" void BgField_DrawAnimatedPass(BgField *bgField)
{
    int r0 = CharaRes_AllReady();
    if (r0 == 0) {
        return;
    }
    if (bgField->map == 0) {
        return;
    }
    int r1 = Field_HasFlag(0x8000);
    if (r1 != 0) {
        return;
    }
    BgField_DrawAnimatedParts(0);
    return;
}
