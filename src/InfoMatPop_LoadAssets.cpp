#include "game/file_ref_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/info_mat_pop_globals.h"

extern "C" {
typedef struct Assets {
    void *left, *right;
} Assets;

extern const char s_interface_infomatpop_0000_dat[1], s_interface_infomatpop_0000_mob[1],
    s_interface_infomatpop_0000_txb[1], s_interface_infomatpop_msg_bin[1];

unsigned char InfoMatPop_LoadAssets(void)
{
    Assets *assets = ((Assets *)&g_InfoMatPopText);
    ((Assets *)&g_InfoMatPopText)->left = 0;
    assets->right = 0;
    if (!LayoutRes_Load(s_interface_infomatpop_0000_dat, 0x412, (void *)1))
        return 0;
    LayoutRes_CenterScripts(0x412);
    if (!ResTable_Add(s_interface_infomatpop_0000_mob, 0x412))
        return 0;
    if (!TexBank_Load((char *)s_interface_infomatpop_0000_txb, 0x139, 0))
        return 0;
    int loaded = FileRef_Load((int)s_interface_infomatpop_msg_bin, (FileRef *)&assets->left, (int)&assets->right);
    if (loaded != 0)
        goto success;
    return 0;
success:
    return 1;
}
}
