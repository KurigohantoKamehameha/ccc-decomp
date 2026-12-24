#include "game/dialog_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/layout_funcs.h"

extern "C" int g_DialogMotionCount;
extern "C" char s_interface_dialog_0000_dat[];
extern "C" char s_interface_dialog_0000_mob[];
extern "C" char s_interface_cmn_dialog_bin[];
extern "C" char g_DialogText[];
extern "C" char g_DialogTextSize[];

int Dialog_LoadAssets(void)
{
    int r0 = (int)LayoutRes_Load((const char *)(&s_interface_dialog_0000_dat), 0x41E, (void *)g_DialogMotionCount);
    if (r0 == 0) {
        return 0;
    }
    int r1 = LayoutRes_CenterScripts(0x41E);
    if (r1 == 0) {
        return 0;
    }
    int r2 = (int)ResTable_Add((const char *)(&s_interface_dialog_0000_mob), 0x41E);
    if (r2 == 0) {
        return 0;
    }
    FileRef_Load((int)(&s_interface_cmn_dialog_bin), (FileRef *)(&g_DialogText), (int)(&g_DialogTextSize));
    return 1;
}
