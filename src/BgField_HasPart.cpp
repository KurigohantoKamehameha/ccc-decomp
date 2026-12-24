#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

struct E {
    int a;
    int id;
    char pad[0x28];
};

int BgField_HasPart(BgField *bgField, void *k)
{
    if (((E *)bgField->partListEnd) - ((E *)bgField->partList)) {
        E *end;
        for (E *it = (E *)BgField_PartsBegin(bgField), *x = (end = (E *)BgField_PartsEnd(bgField), (E *)0); it != end; it++) {
            if (it && it->id == ((E *)k)->id)
                return 1;
        }
    }
    return 0;
}
