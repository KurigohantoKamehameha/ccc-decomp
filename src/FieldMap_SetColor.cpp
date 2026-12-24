#include "game/field_map.h"
#include "game/field_map_funcs.h"

struct X {
    unsigned flags;
    char pad[0x1E0 - 4];
    int f1E0;
};

struct E {
    unsigned flags;
    char p4[0xC];
    X x;
    char pad[0x6C0 - 0x10 - sizeof(X)];
};

void FieldMap_SetColor(FieldMap *map, int v)
{
    if (map->script) {
        for (int i = 0; i < 5; i++) {
            E *e = &((E *)map->models)[i];
            if (e->flags & 1) {
                X *x = &e->x;
                x->f1E0 = v;
                x->flags |= 0x80;
            }
        }
    }
}
