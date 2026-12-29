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

extern void __vec_delete(void *, int, int, void (*)(void), int, int);

void BattleMenu_Dtor(struct BattleHud *screen, unsigned int flags)
{
    if (screen != (void *)0x0) {
        BattleMenu_Unload(screen);
        __vec_delete(screen->scrollStates, 3, 0x40, (void (*)())ScrollBarState_Dtor, 0, 0);
        ScrollBar_Dtor(screen->scrollBar, 2);
        Layout_Dtor(&screen->indicator, 2);
        FileBuf_Dtor((int)screen->text, 2);
        PopupDialog_Dtor((PopupDialog *)screen->dialog, 2);
        FadeRect_Dtor(screen->messageFade, 2);
        FadeRect_Dtor(screen->resultFade, 2);
        __vec_delete(screen->damageSurfaces, 2, 0x50, (void (*)())Surface_Dtor, 0, 0);
        Layout_Delete(&screen->helpLayout, 2);
        Layout_Delete(&screen->l420, 2);
        Layout_Delete(&screen->l3C0, 2);
        Layout_Delete(&screen->vsLayout, 2);
        Layout_Delete(&screen->turnLimitLayout, 2);
        __vec_delete(screen->recoveryLayouts, 2, 0x60, (void (*)())Layout_Delete, 0, 0);
        Layout_Delete(&screen->evenLayout, 2);
        Layout_Delete(&screen->resultLayout, 2);
        __vec_delete(screen->damageLayouts, 2, 0x60, (void (*)())Layout_Delete, 0, 0);
        Layout_Delete(&screen->supportLayout, 2);
        Layout_Delete(&screen->cmdLayout, 2);
        if ((flags & 1) != 0) {
            Mem_Free(screen);
        }
    }
}

typedef struct L {
    char d[0x60];
} L;

void BattleMenu_Unload(BattleHud *hud)
{
    int i;
    Battle *battle;
    MenuIndicator_Release(&hud->indicator);
    ScrollBar_Release(hud->scrollBar);
    BattleHud_SetHelpText(hud, 0, 0);
    Layout_Release((Layout *)((L *)&(*(L *)&hud->helpLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->l420)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->cmdLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->supportLayout)));
    for (i = 0; i < 2; i++) {
        Layout_Release((Layout *)(&((L *)hud->damageLayouts)[i]));
        Layout_Release((Layout *)(&((L *)hud->recoveryLayouts)[i]));
    }
    Layout_Release((Layout *)((L *)&(*(L *)&hud->resultLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->evenLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->turnLimitLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->l3C0)));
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
        Sound_ReleaseSe((int)g_Sound, g_ResultSe, 0);
    CharaAssets_Free();
}
