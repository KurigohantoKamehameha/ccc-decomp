#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
int Poem_GetTextId(void *);
int EffectSystem_Close(unsigned char);
int EffectSystem_RemovePack(int);
extern int g_Sound;

void Poem_Unload(void *arg0)
{
    int var_s1;
    unsigned char temp_a0;
    void *var_s0;

    Layout_Release(((void *)((signed char *)arg0 + 0xB0)));
    Layout_Release(((void *)((signed char *)arg0 + 0x50)));
    TexBank_Free(Poem_GetTextId(arg0));
    ResTable_Remove(0x419);
    ResTable_Remove(0x418);
    LayoutRes_Unload(0x40F);
    LayoutRes_Unload(0x40E);
    temp_a0 = (*(unsigned char *)((char *)arg0 + 0x169));
    var_s1 = 1;
    if (temp_a0 != 0) {
        EffectSystem_Close(temp_a0);
        var_s1 = 1;
    }
    var_s0 = ((void *)((signed char *)arg0 + 4));
    do {
        EffectSystem_RemovePack((*(int *)((char *)var_s0 + 0x148)));
        File_Free((*(int *)((char *)var_s0 + 0x148)));
        (*(int *)((char *)var_s0 + 0x148)) = 0;
        var_s1 -= 1;
        var_s0 = (void *)((signed char *)var_s0 - 4);
    } while (var_s1 >= 0);
    Sound_FreeBank(g_Sound, 0xB);
}

#ifdef __cplusplus
}
#endif
