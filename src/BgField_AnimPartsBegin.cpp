#include "game/bg_field.h"

extern "C" int BgField_AnimPartsBegin(BgField *p0)
{
    if (((p0->animPartListEnd - p0->animPartList) / 0x260) != 0) {
        return p0->animPartList;
    }
    return 0;
}
