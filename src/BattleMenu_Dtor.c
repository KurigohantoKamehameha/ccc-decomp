#include "game/funcs.h"
#include "game/battle_hud.h"
extern void __vec_delete(void *, int, int, void (*)(void), int, int);
extern void ScrollBarState_Dtor(void), Surface_Dtor(void), Layout_Delete();
extern int FileBuf_Dtor();
extern int BattleMenu_Unload();
extern int PopupDialog_Dtor();
extern int Layout_Dtor();
extern int ScrollBar_Dtor();
extern int FadeRect_Dtor();

void BattleMenu_Dtor(struct BattleHud *screen, unsigned int flags)
{
    if (screen != (void *)0x0) {
        BattleMenu_Unload(screen);
        __vec_delete(screen->fA10, 3, 0x40, ScrollBarState_Dtor, 0, 0);
        ScrollBar_Dtor(screen->f980, 2);
        Layout_Dtor(&screen->l920, 2);
        FileBuf_Dtor(screen->f710, 2);
        PopupDialog_Dtor(screen->f5E0, 2);
        FadeRect_Dtor(screen->f5B0, 2);
        FadeRect_Dtor(screen->f580, 2);
        __vec_delete(screen->f4E0, 2, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&screen->l480, 2);
        Layout_Delete(&screen->l420, 2);
        Layout_Delete(&screen->l3C0, 2);
        Layout_Delete(&screen->l360, 2);
        Layout_Delete(&screen->l300, 2);
        __vec_delete(screen->l240, 2, 0x60, Layout_Delete, 0, 0);
        Layout_Delete(&screen->l1E0, 2);
        Layout_Delete(&screen->l180, 2);
        __vec_delete(screen->lC0, 2, 0x60, Layout_Delete, 0, 0);
        Layout_Delete(&screen->l60, 2);
        Layout_Delete(&screen->l0, 2);
        if ((flags & 1) != 0) {
            Mem_Free(screen);
        }
    }
}
