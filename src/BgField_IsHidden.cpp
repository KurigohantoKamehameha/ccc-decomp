#include "game/bg_field.h"

extern "C" int BgField_IsHidden(BgField *bgField)
{
    return ((bgField->flags & 0x2) != 0);
}
