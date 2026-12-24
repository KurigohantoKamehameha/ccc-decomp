#include "game/funcs.h"
extern "C" int g_Sound;
extern "C" char D_089BBBE8[];
extern "C" int ResTable_Remove(int);
extern "C" int DayEnd_SetState(int, void *, int);

extern "C" int DayEnd_Unload(int p0)
{
    Layout_Release((void *)((p0 + 80)));
    Sound_FreeBank(g_Sound, 0x7);
    TexBank_Free(0x271);
    ResTable_Remove(0x43D);
    LayoutRes_Unload(0x43D);
    int r5 = DayEnd_SetState((p0 + 176), (&D_089BBBE8), 0);
    return r5;
}
