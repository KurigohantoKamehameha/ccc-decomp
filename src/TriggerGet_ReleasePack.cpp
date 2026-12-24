#include "game/trigger_get.h"

extern "C" char D_089BC238[];
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);
extern "C" int Pak_Release(void *);

extern "C" int TriggerGet_ReleasePack(TriggerGet *p0)
{
    LayoutRes_Unload(0x47);
    TexBank_Free(0x108);
    ResTable_Remove(0x1F);
    if (!(((int)p0->mob) == 0)) {
        Mob_Delete(((int)p0->mob));
    }
    int r4 = Pak_Release((&D_089BC238));
    return r4;
}
