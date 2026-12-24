#include "game/trigger_get.h"

extern "C" char D_089BC238[];
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);
extern "C" int Pak_Release(void *);

extern "C" int TriggerGet_ReleasePack(TriggerGet *triggerGet)
{
    LayoutRes_Unload(0x47);
    TexBank_Free(0x108);
    ResTable_Remove(0x1F);
    if (!(((int)triggerGet->mob) == 0)) {
        Mob_Delete(((int)triggerGet->mob));
    }
    int r4 = Pak_Release((&D_089BC238));
    return r4;
}
