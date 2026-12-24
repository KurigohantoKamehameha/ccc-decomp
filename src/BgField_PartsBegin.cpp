#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

int BgField_PartsBegin(BgField *bgField)
{
    if (((bgField->partListEnd - bgField->partList) / 0x30) != 0) {
        return bgField->partList;
    }
    return 0;
}
