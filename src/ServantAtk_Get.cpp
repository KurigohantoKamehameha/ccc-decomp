#include "game/libc_funcs.h"
#include "game/servant_atk_funcs.h"
#include "game/servant_atk_globals.h"

extern "C" {
typedef struct AtkEnt {
    char b[0x3A];
} AtkEnt;

int ServantAtk_Get(void *out, int id)
{
    if (id < 0x28 || id >= 0x96) {
        memset(out, 0, sizeof(AtkEnt));
        return 0;
    }
    id -= 0x28;
    memcpy(out, &((AtkEnt *)g_ServantAtkTbl)[id], sizeof(AtkEnt));
    return 1;
}
}
