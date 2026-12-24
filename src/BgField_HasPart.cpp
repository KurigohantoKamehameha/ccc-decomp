#include "game/bg_field.h"

struct E {
    int a;
    int id;
    char pad[0x28];
};

extern "C" E *BgField_PartsBegin(BgField *);
extern "C" E *BgField_PartsEnd(BgField *);

extern "C" int BgField_HasPart(BgField *bgField, void *k)
{
    if (((E *)bgField->partListEnd) - ((E *)bgField->partList)) {
        E *end;
        for (E *it = BgField_PartsBegin(bgField), *x = (end = BgField_PartsEnd(bgField), (E *)0); it != end; it++) {
            if (it && it->id == ((E *)k)->id)
                return 1;
        }
    }
    return 0;
}
