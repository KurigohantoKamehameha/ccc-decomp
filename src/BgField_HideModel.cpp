#include "game/bg_field.h"
#include "game/bg_field_model.h"

extern "C" void BgField_HideModel(BgField *s, int i)
{
    BgFieldModel *e = &((BgFieldModel *)s->models)[i];
    if (e && (e->flags & 1)) {
        e->flags &= ~1;
        e->flags |= 0x20;
    }
}
