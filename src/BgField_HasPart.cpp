#include "game/bg_field.h"

struct E {
    int a;
    int id;
    char pad[0x28];
};

extern "C" E *BgField_PartsBegin(BgField *);
extern "C" E *BgField_PartsEnd(BgField *);

extern "C" int BgField_HasPart(BgField *v, E *k)
{
    if (((E *)v->partListEnd) - ((E *)v->partList)) {
        E *end;
        for (E *it = BgField_PartsBegin(v), *x = (end = BgField_PartsEnd(v), (E *)0); it != end; it++) {
            if (it && it->id == k->id)
                return 1;
        }
    }
    return 0;
}
