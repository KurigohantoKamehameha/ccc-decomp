#include "game/effect_lists_funcs.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_system_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Flags {
    unsigned int b0 : 1, b1 : 1, b2 : 1, b3 : 1, rest : 28;
} Flags;

typedef struct Hdr {
    unsigned short off;
} Hdr;

int EffectSystem_CreateByName(void *p, int z)
{
    int n;

    union {
        Hdr *h;
        char *c;
    } u;

    if ((((Flags *)&g_EffectSystem)->b2 || ((Flags *)&g_EffectSystem)->b3) && p) {
        if (EffectPackPool_FindEffect((EffectPack **)&n, (int *)&u, (int)p)) {
            if (u.h->off)
                return (int)EffectLists_NewEffect((int)u.h, (int)(u.c + u.h->off), (EffectPack *)n, z);
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
