#include "game/bg_field.h"

extern "C" int BgField_AnimPartsBegin(BgField *bgField)
{
    if (((bgField->animPartListEnd - bgField->animPartList) / 0x260) != 0) {
        return bgField->animPartList;
    }
    return 0;
}
