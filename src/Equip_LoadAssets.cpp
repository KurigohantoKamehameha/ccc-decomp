#include "game/screen_state.h"
#include "game/equip_menu.h"
#include "game/equip_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct AssetBuffer {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct StateHandler StateHandler;

extern const char s_interface_equip_msg_bin[1];
extern AssetBuffer g_EquipText;
extern const char s_interface_equip_equip_all_00_dat[1];
extern const char s_interface_equip_0000_mob[1];
extern const char s_interface_equip_equip_00_txb[1];
extern const ScreenStateFunc Equip_Unload_method;
extern const ScreenStateFunc EquipMenu_UpdateMain_method;

void Equip_LoadAssets(EquipMenu *menu)
{
    switch (menu->state.phase) {
    case 0: {
        g_EquipText.data = 0;
        g_EquipText.size = 0;
        if (!LayoutRes_Load(s_interface_equip_equip_all_00_dat, 0x413, (void *)1)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        if (!ResTable_Add(s_interface_equip_0000_mob, 0x413)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        if (!TexBank_Load((char *)s_interface_equip_equip_00_txb, 0x132, 0)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        if (!FileRef_Load((int)s_interface_equip_msg_bin, (FileRef *)&g_EquipText.data, (int)&g_EquipText.size)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        Task_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_EquipText.data, g_EquipText.size);
        Task_SetState(&menu->state, EquipMenu_UpdateMain_method, 0);
        break;
    }
    }
}
}
