#include "game/screen_state.h"
#include "game/status_menu.h"
#include "game/chara_assets_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct AssetBuffer {
    void *data;
    unsigned int size;
} AssetBuffer;

extern AssetBuffer g_StatusMenuText;
extern const ScreenStateFunc StatusMenu_UpdateOpen_method;
extern const ScreenStateFunc StatusMenu_Unload_method;
extern char s_interface_status_msg_bin[1];
extern char s_interface_status_0000_dat[1];
extern char s_interface_status_0000_mob[1];
extern char s_interface_status_0000_txb[1];

void StatusMenu_LoadAssets(StatusMenu *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0:
        g_StatusMenuText.data = 0;
        g_StatusMenuText.size = 0;
        CharaAssets_Request();
        if (!LayoutRes_Load(s_interface_status_0000_dat, 0x407, (void *)1) ||
            !ResTable_Add(s_interface_status_0000_mob, 0x407) || !TexBank_Load(s_interface_status_0000_txb, 0x136, 0)) {
            StatusMenu_SetState(&menu->state, StatusMenu_Unload_method, 0);
        } else {
            StatusMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(
                (int)s_interface_status_msg_bin, (FileRef *)&g_StatusMenuText.data, (int)&g_StatusMenuText.size)) {
            StatusMenu_SetState(&menu->state, StatusMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_StatusMenuText.data, g_StatusMenuText.size);
            StatusMenu_SetState(&menu->state, StatusMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
}
