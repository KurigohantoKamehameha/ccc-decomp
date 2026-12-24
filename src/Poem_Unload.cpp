#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/poem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void Poem_Unload(void *arg0)
{
    int var_s1;
    unsigned char temp_a0;
    void *var_s0;

    Layout_Release((Layout *)(void *)((signed char *)arg0 + 0xB0));
    Layout_Release((Layout *)(void *)((signed char *)arg0 + 0x50));
    TexBank_Free(Poem_GetTextId((Poem *)arg0));
    ResTable_Remove(0x419);
    ResTable_Remove(0x418);
    LayoutRes_Unload(0x40F);
    LayoutRes_Unload(0x40E);
    temp_a0 = (*(unsigned char *)((char *)arg0 + 0x169));
    var_s1 = 1;
    if (temp_a0 != 0) {
        EffectSystem_Close();
        var_s1 = 1;
    }
    var_s0 = ((void *)((signed char *)arg0 + 4));
    do {
        EffectSystem_RemovePack((*(int *)((char *)var_s0 + 0x148)));
        File_Free((void *)(*(int *)((char *)var_s0 + 0x148)));
        (*(int *)((char *)var_s0 + 0x148)) = 0;
        var_s1 -= 1;
        var_s0 = (void *)((signed char *)var_s0 - 4);
    } while (var_s1 >= 0);
    Sound_FreeBank((Sound *)g_Sound, 0xB);
}

#ifdef __cplusplus
}
#endif
