#include "game/screen_state.h"
#include "game/osioki.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/osioki_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sg_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/osioki_globals.h"
#include "game/sound_globals.h"

extern "C" {
typedef struct Buffer {
    void *data;
    unsigned int size;
} Buffer;

extern char s_interface_osioki_msg_bin[1], s_effect_field_ef_evt_Punish_efp[1];
extern const ScreenStateFunc Osioki_Unload_method;
extern const ScreenStateFunc Osioki_UpdateOpen_method;
extern char s_interface_osioki_os_start_dat[1], s_interface_osioki_os_select_dat[1], s_interface_osioki_os_cur_dat[1],
    s_interface_osioki_os_filter_dat[1], s_interface_osioki_os_hp_all_dat[1];
extern char s_interface_osioki_os_mot_mob[1], s_interface_sg_sg_mot_mob[1], s_interface_osioki_os_select_txb[1];

void Osioki_LoadAssets(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        g_OsiokiText.data = 0;
        g_OsiokiText.size = 0;
        if (!LayoutRes_Load(s_interface_osioki_os_start_dat, 0x432, (void *)1) ||
            !LayoutRes_Load(s_interface_osioki_os_select_dat, 0x433, (void *)1) ||
            !LayoutRes_Load(s_interface_osioki_os_cur_dat, 0x434, (void *)1) ||
            !LayoutRes_Load(s_interface_osioki_os_filter_dat, 0x435, (void *)1) ||
            !LayoutRes_Load(s_interface_osioki_os_hp_all_dat, 0x437, (void *)1) ||
            !LayoutRes_Load((const char *)Osioki_MakeDatPath(osioki, osioki->charaId), 0x436, (void *)1) ||
            !LayoutRes_Load((const char *)Sg_MakeDatPath(osioki, osioki->charaId), 0x42C, (void *)1) ||
            !ResTable_Add(s_interface_osioki_os_mot_mob, 0x433) || !ResTable_Add(s_interface_sg_sg_mot_mob, 0x42C) ||
            !TexBank_Load(s_interface_osioki_os_select_txb, 0x294, 0) ||
            !TexBank_Load((char *)Osioki_MakeTxbPath(osioki, osioki->charaId), 0x295, 0) ||
            !TexBank_Load((char *)Sg_MakeTxbPath(osioki, osioki->charaId), 0x265, 0)) {
            Osioki_SetState(&osioki->state, Osioki_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x432) || !LayoutRes_CenterScripts(0x433) || !LayoutRes_CenterScripts(0x434) ||
            !LayoutRes_CenterScripts(0x435) || !LayoutRes_CenterScripts(0x437) || !LayoutRes_CenterScripts(0x436) ||
            !LayoutRes_CenterScripts(0x42C)) {
            Osioki_SetState(&osioki->state, Osioki_Unload_method, 0);
            return;
        }
        Osioki_SetPhase(&osioki->state, 1);
        break;
    case 1:
        FileRef_Load((int)s_interface_osioki_msg_bin, (FileRef *)&g_OsiokiText.data, (int)&g_OsiokiText.size);
        FileRef_Set((PopupDialog *)&osioki->text, (int)g_OsiokiText.data, g_OsiokiText.size);
        Sound_LoadBank((Sound *)g_Sound, 14);
        osioki->effectPack = File_Load(s_effect_field_ef_evt_Punish_efp, 0, 0, -1, 0, 0);
        EffectSystem_AddPack((int)osioki->effectPack, 1, 0);
        if (!EffectSystem_IsOpen()) {
            EffectSystem_Open();
            osioki->openedEffects = 1;
        }
        Osioki_SetState(&osioki->state, Osioki_UpdateOpen_method, 0);
        break;
    }
}
}
