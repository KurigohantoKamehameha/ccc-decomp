#include "game/field_map_funcs.h"

extern "C" {
typedef struct Sub {
    char p[0x1E0];
    int v;
} Sub;

void FieldMap_FadeBack(unsigned int *map, unsigned int param_2)
{
    int iVar1;
    if (map[1] != 0) {
        if (param_2 == 0) {
            map[0x19] = -1;
            map[0x18] = -1;
            FieldMap_SetColor((FieldMap *)map, map[0x15]);
            return;
        }
        map[0x19] = 0x1a * 0;
        map[0x18] = param_2;
        iVar1 = (map[0x1a] = ((Sub *)((*map) + 0x10))[0].v);
        map[0x1b] = map[0x15];
        map[0x1c] = map[0x1a];
    }
    return;
}
}
