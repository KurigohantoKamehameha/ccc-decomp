#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
typedef struct Assets
{
    void *left, *right;
} Assets;

extern Assets g_InfoMatPopText;
extern const char s_interface_infomatpop_0000_dat[1], s_interface_infomatpop_0000_mob[1],
    s_interface_infomatpop_0000_txb[1], s_interface_infomatpop_msg_bin[1];
extern void LayoutRes_CenterScripts(int);

unsigned char InfoMatPop_LoadAssets(void)
{
    Assets *assets = &g_InfoMatPopText;
    g_InfoMatPopText.left = 0;
    assets->right = 0;
    if (!LayoutRes_Load((void *)s_interface_infomatpop_0000_dat, 0x412, (void *)1))
        return 0;
    LayoutRes_CenterScripts(0x412);
    if (!ResTable_Add((void *)s_interface_infomatpop_0000_mob, 0x412))
        return 0;
    if (!TexBank_Load((void *)s_interface_infomatpop_0000_txb, 0x139, 0))
        return 0;
    int loaded = FileRef_Load((int)s_interface_infomatpop_msg_bin, &assets->left, (int)&assets->right);
    if (loaded != 0)
        goto success;
    return 0;
success:
    return 1;
}
}
