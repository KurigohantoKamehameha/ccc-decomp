#include "game/bg_field.h"
#include "game/bg_field_model.h"

extern "C" void BgField_HideModel(BgField *bgField, int i)
{
    BgFieldModel *e = &((BgFieldModel *)bgField->models)[i];
    if (e && (e->flags & 1)) {
        e->flags &= ~1;
        e->flags |= 0x20;
    }
}
