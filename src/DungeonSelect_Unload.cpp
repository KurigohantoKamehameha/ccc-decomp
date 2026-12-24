#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
int DungeonSelect_SetState(void *, int *, int);
extern int D_089BC790;
extern int g_Sound;

void DungeonSelect_Unload(void *arg0)
{
    Layout_Release(((void *)((signed char *)arg0 + 0xB0)));
    Layout_Release(((void *)((signed char *)arg0 + 0x50)));
    File_Free((*(int *)((char *)arg0 + 0x300)));
    Sound_FreeBank(g_Sound, 0xA);
    TexBank_Free(0x26C);
    ResTable_Remove(0x42E);
    LayoutRes_Unload(0x42F);
    LayoutRes_Unload(0x42E);
    DungeonSelect_SetState(((void *)((signed char *)arg0 + 0x110)), &D_089BC790, 0);
}

#ifdef __cplusplus
}
#endif
