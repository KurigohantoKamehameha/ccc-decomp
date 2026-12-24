#include "game/screen_state.h"
#include "game/osioki.h"
#include "game/effect_system_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/osioki_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/osioki_globals.h"
#include "game/sound_globals.h"
extern const ScreenStateFunc Osioki_ReleasePack_method;

void Osioki_Unload(Osioki *screen)

{
    Layout_Release((void *)((char *)&screen->startLayout));
    Layout_Release((void *)((char *)&screen->cursorLayout));
    Layout_Release((void *)((char *)&screen->selectLayout));
    Layout_Release((void *)((char *)&screen->filterLayout));
    Layout_Release((void *)((char *)&screen->charaLayout));
    Layout_Release((void *)((char *)&screen->sgLayout));
    Layout_Release((void *)((char *)&screen->hpLayout));
    if (screen->effectPack) {
        EffectSystem_RemovePack(screen->effectPack);
        File_Free(screen->effectPack);
        screen->effectPack = 0;
    }
    if (screen->openedEffects)
        EffectSystem_Close();
    Sound_FreeBank(g_Sound, 0xe);
    FileBuf_Release((void *)((char *)&screen->text));
    FileRef_Free(((int *)&g_OsiokiText));
    TexBank_Free(0x265);
    TexBank_Free(0x295);
    TexBank_Free(0x294);
    ResTable_Remove(0x42c);
    ResTable_Remove(0x433);
    LayoutRes_Unload(0x42c);
    LayoutRes_Unload(0x436);
    LayoutRes_Unload(0x437);
    LayoutRes_Unload(0x435);
    LayoutRes_Unload(0x434);
    LayoutRes_Unload(0x433);
    LayoutRes_Unload(0x432);
    ((int *)&g_OsiokiText)[0] = 0;
    ((int *)&g_OsiokiText)[1] = 0;
    Osioki_SetState((void *)((char *)&screen->state), Osioki_ReleasePack_method, '\0');
}
