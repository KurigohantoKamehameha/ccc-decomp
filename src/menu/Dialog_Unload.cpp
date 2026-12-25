#include "game/dialog_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_DialogText;
extern int g_DialogTextSize;

void Dialog_Unload(void)
{
    FileRef_Free((FileRef *)&g_DialogText);
    g_DialogText = 0;
    g_DialogTextSize = 0;
    ResTable_Remove(0x41E);
    LayoutRes_Unload(0x41E);
}

#ifdef __cplusplus
}
#endif
