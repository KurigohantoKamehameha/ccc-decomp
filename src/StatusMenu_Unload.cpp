#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FileRef_Free(int *);
int CharaAssets_Free();
int MenuIndicator_Release(int);
int StatusMenu_ReleaseGauges(int);
int StatusMenu_ReleaseServantGauges(int);
int StatusMenu_ReleaseExtraPanel(int);
int ResTable_Remove(int);
int StatusMenu_SetState(int, int *, int);
extern int StatusMenu_ReleasePack_method;
extern int g_StatusMenuText;

void StatusMenu_Unload(int arg0)
{
    CharaAssets_Free();
    StatusMenu_ReleaseGauges(arg0 + 0xB0);
    StatusMenu_ReleaseServantGauges(arg0 + 0x360);
    StatusMenu_ReleaseExtraPanel(arg0 + 0xB10);
    MenuIndicator_Release(arg0 + 0xF20);
    Layout_Release((void *)(arg0 + 0x50));
    FileRef_Free(&g_StatusMenuText);
    TexBank_Free(0x136);
    ResTable_Remove(0x407);
    LayoutRes_Unload(0x407);
    StatusMenu_SetState(arg0 + 0xF8C, &StatusMenu_ReleasePack_method, 0);
}

#ifdef __cplusplus
}
#endif
