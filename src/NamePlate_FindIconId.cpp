#include "game/named_id.h"
#include "game/libc_funcs.h"
#include "game/name_plate_funcs.h"
extern "C" {
extern NamedId D_08A1F504[0x26];

int NamePlate_FindIconId(const char *name)
{
    int r = -1;
    unsigned int i;
    for (i = 0; i < 0x26; i++) {
        if (strcmp(D_08A1F504[i].name, name) == 0) {
            r = D_08A1F504[i].id;
            break;
        }
    }
    return r;
}
}
