#include "game/trigger_use.h"

extern "C" int g_Sound;
extern "C" char D_089BC310[];
extern "C" int Sound_StopStream(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int Sound_FreeBank(int, int);
extern "C" int Mob_Delete(int);
extern "C" int Pak_Release(void *);

extern "C" int TriggerUse_ReleasePack(TriggerUse *triggerUse)
{
    Sound_StopStream(g_Sound);
    LayoutRes_Unload(0x48);
    TexBank_Free(0x107);
    ResTable_Remove(0x20);
    Sound_FreeBank(g_Sound, 0xD4);
    if (!(((int)triggerUse->mob) == 0)) {
        Mob_Delete(((int)triggerUse->mob));
    }
    int r6 = Pak_Release((&D_089BC310));
    return r6;
}
