#include "game/option_menu.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/option_menu_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct AssetBuffer
{
    void *data;
    unsigned int size;
} AssetBuffer;

extern AssetBuffer g_OptionMenuText;
extern char OptionMenu_UpdateOpen_method[1];
extern char OptionMenu_Unload_method[1];
extern char s_interface_option_msg_bin[1];
extern char s_interface_option_0000_dat[1];
extern char s_interface_option_0001_dat[1];
extern char s_interface_option_0000_mob[1];
extern char s_interface_option_0001_mob[1];
extern char s_interface_option_option_00_txb[1];
extern void OptionMenu_SetState(void *, char *, int);

void OptionMenu_LoadAssets(OptionMenu *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0:
        g_OptionMenuText.data = 0;
        g_OptionMenuText.size = 0;
        if (!LayoutRes_Load(s_interface_option_0000_dat, 0x415, (void *)1) ||
            !LayoutRes_Load(s_interface_option_0001_dat, 0x416, (void *)1) ||
            !ResTable_Add(s_interface_option_0000_mob, 0x415) || !ResTable_Add(s_interface_option_0001_mob, 0x416) ||
            !TexBank_Load(s_interface_option_option_00_txb, 0x13B, 0)) {
            OptionMenu_SetState(((char *)&menu->state), OptionMenu_Unload_method, 0);
        } else {
            OptionMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (!FileRef_Load((int)s_interface_option_msg_bin, (FileRef *)&g_OptionMenuText.data, (int)&g_OptionMenuText.size)) {
            OptionMenu_SetState(((char *)&menu->state), OptionMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_OptionMenuText.data, g_OptionMenuText.size);
            OptionMenu_SetState(((char *)&menu->state), OptionMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
}
