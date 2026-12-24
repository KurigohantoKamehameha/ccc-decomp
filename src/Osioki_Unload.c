#include "game/funcs.h"
#include "game/protos.h"
#include "game/osioki.h"
extern void *g_Sound;
extern char Osioki_ReleasePack_method[1];
extern int g_OsiokiText[2];
extern int EffectSystem_Close();
extern int EffectSystem_RemovePack();
extern int Osioki_SetState();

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
    FileRef_Free(g_OsiokiText);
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
    g_OsiokiText[0] = 0;
    g_OsiokiText[1] = 0;
    Osioki_SetState((void *)((char *)&screen->state), Osioki_ReleasePack_method, '\0');
}
