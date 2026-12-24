#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

extern "C" {
struct Unit {
    unsigned int flags;
    char pad0[0x151];
    bool visible;
    char pad1[0x6C0 - 0x156];

    bool Active() const { return flags & 1; }

    void SetVisible(int v) { visible = v; }
};

void BgField_SetModelsVisible(BgField *bgField, bool visible)
{
    for (int i = 0; i < 5; i++) {
        Unit *u = &((Unit *)bgField->models)[i];
        if (u && u->Active())
            u->SetVisible(visible);
    }
}
}
