#include "game/addr.h"
#include "game/sg_funcs.h"
#include "game/array_funcs.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_hud_globals.h"
#include "game/battle_menu_funcs.h"
#include "game/chara_assets_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/surface_funcs.h"
#include "game/tex_bank_funcs.h"

void BattleMenu_Dtor(struct BattleHud *hud, unsigned int mode)
{
    if (hud != 0x0) {
        BattleMenu_Unload(hud);
        __vec_delete(hud->scrollStates, 3, 0x40, ScrollBarState_Dtor, 0, 0);
        ScrollBar_Dtor(&hud->scrollBar, 2);
        Layout_Dtor(&hud->indicator, 2);
        FileBuf_Dtor((Addr)hud->text, 2);
        PopupDialog_Dtor((PopupDialog *)hud->dialog, 2);
        FadeRect_Dtor(hud->messageFade, 2);
        FadeRect_Dtor(hud->resultFade, 2);
        __vec_delete(hud->damageSurfaces, 2, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&hud->helpLayout, 2);
        Layout_Delete(&hud->l420, 2);
        Layout_Delete(&hud->l3C0, 2);
        Layout_Delete(&hud->vsLayout, 2);
        Layout_Delete(&hud->turnLimitLayout, 2);
        __vec_delete(hud->recoveryLayouts, 2, 0x60, Layout_Delete, 0, 0);
        Layout_Delete(&hud->evenLayout, 2);
        Layout_Delete(&hud->resultLayout, 2);
        __vec_delete(hud->damageLayouts, 2, 0x60, Layout_Delete, 0, 0);
        Layout_Delete(&hud->supportLayout, 2);
        Layout_Delete(&hud->cmdLayout, 2);
        if ((mode & 1) != 0) {
            Mem_Free(hud);
        }
    }
}

void BattleMenu_Unload(BattleHud *hud)
{
    int i;
    Battle *battle;
    MenuIndicator_Release(&hud->indicator);
    ScrollBar_Release(&hud->scrollBar);
    BattleHud_SetHelpText(hud, 0, 0);
    Layout_Release(&hud->helpLayout);
    Layout_Release(&hud->l420);
    Layout_Release(&hud->cmdLayout);
    Layout_Release(&hud->supportLayout);
    for (i = 0; i < 2; i++) {
        Layout_Release(&hud->damageLayouts[i]);
        Layout_Release(&hud->recoveryLayouts[i]);
    }
    Layout_Release(&hud->resultLayout);
    Layout_Release(&hud->evenLayout);
    Layout_Release(&hud->turnLimitLayout);
    Layout_Release(&hud->l3C0);
    FileBuf_Release((FileBuffer *)hud->text);
    battle = Battle_Get();
    if (battle && battle->turnLimit > 0)
        TexBank_Free(0x1F6);
    TexBank_Free(0x1F5);
    TexBank_Free(0x1F4);
    TexBank_Free(0x1F9);
    ResTable_Remove(0x7D0);
    LayoutRes_Unload(0x7DD);
    LayoutRes_Unload(0x7DC);
    LayoutRes_Unload(0x7D0);
    LayoutRes_Unload(0x7D1);
    LayoutRes_Unload(0x7D2);
    LayoutRes_Unload(0x7D3);
    LayoutRes_Unload(0x7D4);
    LayoutRes_Unload(0x7D5);
    LayoutRes_Unload(0x7D6);
    LayoutRes_Unload(0x7D7);
    LayoutRes_Unload(0x7DB);
    if (battle && battle->turnLimit > 0)
        LayoutRes_Unload(0x7D8);
    BattleHud_ReleaseVs(hud);
    if (g_ResultSe != -1)
        Sound_ReleaseSe((Addr)g_Sound, g_ResultSe, 0);
    CharaAssets_Free();
}
