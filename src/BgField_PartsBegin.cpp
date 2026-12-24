#include "game/bg_field.h"

extern "C" int BgField_PartsBegin(BgField *p0)
{
    if (((p0->partListEnd - p0->partList) / 0x30) != 0) {
        return p0->partList;
    }
    return 0;
}
