#include "game/beginning.h"

extern "C" int g_Sound;
extern "C" char D_089BC468[];
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int Sound_FreeBank(int, int);
extern "C" int Mob_Delete(int);
extern "C" int Pak_Release(void *);

extern "C" int Beginning_ReleasePack(Beginning *p0)
{
    LayoutRes_Unload(0x45);
    TexBank_Free(0x10B);
    ResTable_Remove(0x1D);
    Sound_FreeBank(g_Sound, 0x91);
    Sound_FreeBank(g_Sound, 0xA9);
    if (!(((int)p0->mob) == 0)) {
        Mob_Delete(((int)p0->mob));
    }
    int r6 = Pak_Release((&D_089BC468));
    return r6;
}
