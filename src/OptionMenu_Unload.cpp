#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FileRef_Free(int *);
int MenuIndicator_Release(int);
int ResTable_Remove(int);
int OptionMenu_SetState(int, int *, int);
extern int OptionMenu_ReleasePack_method;
extern int g_OptionMenuText;

void OptionMenu_Unload(int arg0)
{
    MenuIndicator_Release(arg0 + 0x7F0);
    Layout_Release((void *)(arg0 + 0xB0));
    Layout_Release((void *)(arg0 + 0x50));
    FileRef_Free(&g_OptionMenuText);
    TexBank_Free(0x13B);
    ResTable_Remove(0x416);
    ResTable_Remove(0x415);
    LayoutRes_Unload(0x416);
    LayoutRes_Unload(0x415);
    OptionMenu_SetState(arg0 + 0x85C, &OptionMenu_ReleasePack_method, 0);
}

#ifdef __cplusplus
}
#endif
