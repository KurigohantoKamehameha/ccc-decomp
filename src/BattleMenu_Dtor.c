#include "game/battle_hud.h"
#include "game/battle_menu_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/surface_funcs.h"
extern void __vec_delete(void *, int, int, void (*)(void), int, int);

void BattleMenu_Dtor(struct BattleHud *screen, unsigned int flags)
{
    if (screen != (void *)0x0) {
        BattleMenu_Unload(screen);
        __vec_delete(screen->scrollStates, 3, 0x40, ScrollBarState_Dtor, 0, 0);
        ScrollBar_Dtor(screen->scrollBar, 2);
        Layout_Dtor(&screen->indicator, 2);
        FileBuf_Dtor(screen->text, 2);
        PopupDialog_Dtor(screen->dialog, 2);
        FadeRect_Dtor(screen->messageFade, 2);
        FadeRect_Dtor(screen->resultFade, 2);
        __vec_delete(screen->damageSurfaces, 2, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&screen->helpLayout, 2);
        Layout_Delete(&screen->l420, 2);
        Layout_Delete(&screen->l3C0, 2);
        Layout_Delete(&screen->vsLayout, 2);
        Layout_Delete(&screen->turnLimitLayout, 2);
        __vec_delete(screen->recoveryLayouts, 2, 0x60, Layout_Delete, 0, 0);
        Layout_Delete(&screen->evenLayout, 2);
        Layout_Delete(&screen->resultLayout, 2);
        __vec_delete(screen->damageLayouts, 2, 0x60, Layout_Delete, 0, 0);
        Layout_Delete(&screen->supportLayout, 2);
        Layout_Delete(&screen->cmdLayout, 2);
        if ((flags & 1) != 0) {
            Mem_Free(screen);
        }
    }
}
