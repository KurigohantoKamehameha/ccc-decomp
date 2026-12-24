#include "game/sg_pack.h"
#include "game/mem_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"

bool SgPack_Create(void)
{
    if (!g_SgPack) {
        struct SgPack *r = 0;
        struct SgPack *p = (struct SgPack *)Mem_New(0x108);
        if (p) {
            SgPack_Ctor(p);
            r = p;
        }
        g_SgPack = r;
    }
    return g_SgPack != 0;
}
