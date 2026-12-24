#include "game/item_menu.h"
#include "game/file_ref_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct AssetBuffer
{
    void *data;
    unsigned int size;
} AssetBuffer;

extern AssetBuffer g_ItemMenuText;
extern char ItemMenu_UpdateOpen_method[1];
extern char ItemMenu_Unload_method[1];
extern char s_interface_item_msg_bin[1];
extern char s_interface_item_item_all_00_dat[1];
extern char s_interface_item_0000_mob[1];
extern char s_interface_item_item_00_txb[1];
extern void ItemMenu_SetState(void *, char *, int);

void ItemMenu_LoadAssets(ItemMenu *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0:
        g_ItemMenuText.data = 0;
        g_ItemMenuText.size = 0;
        if (!LayoutRes_Load(s_interface_item_item_all_00_dat, 0x406, (void *)1) ||
            !ResTable_Add(s_interface_item_0000_mob, 0x406) || !TexBank_Load(s_interface_item_item_00_txb, 0x135, 0)) {
            ItemMenu_SetState(((char *)&menu->state), ItemMenu_Unload_method, 0);
        } else {
            ItemMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (!FileRef_Load((int)s_interface_item_msg_bin, (FileRef *)&g_ItemMenuText.data, (int)&g_ItemMenuText.size)) {
            ItemMenu_SetState(((char *)&menu->state), ItemMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_ItemMenuText.data, g_ItemMenuText.size);
            ItemMenu_SetState(((char *)&menu->state), ItemMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
}
