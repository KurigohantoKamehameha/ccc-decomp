#include "game/funcs.h"
#include "game/protos.h"
extern void *g_Sound;
extern char Osioki_ReleasePack_method[1];
extern int g_OsiokiText[2];
extern int EffectSystem_Close();
extern int EffectSystem_RemovePack();
extern int Osioki_SetState();

void Osioki_Unload(int screen)

{

    Layout_Release((void *)(screen + 0x50));
    Layout_Release((void *)(screen + 0x110));
    Layout_Release((void *)(screen + 0xb0));
    Layout_Release((void *)(screen + 0x170));
    Layout_Release((void *)(screen + 0x1d0));
    Layout_Release((void *)(screen + 0x230));
    Layout_Release((void *)(screen + 0x290));
    if (*(void **)(screen + 0x920)) {
        EffectSystem_RemovePack(*(void **)(screen + 0x920));
        File_Free(*(void **)(screen + 0x920));
        *(void **)(screen + 0x920) = 0;
    }
    if (*(unsigned char *)(screen + 0x930))
        EffectSystem_Close();
    Sound_FreeBank(g_Sound, 0xe);
    FileBuf_Release((void *)(screen + 0x2f0));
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
    Osioki_SetState((void *)(screen + 0x2fc), Osioki_ReleasePack_method, '\0');
}
