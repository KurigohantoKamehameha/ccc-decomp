#include "game/layout.h"
#include "game/shop.h"
#include "game/fade_rect_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/shop_screen_funcs.h"
#include "game/shop_state_funcs.h"
#include "game/sound_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/shop_globals.h"
#include "game/sound_globals.h"

extern "C" {
typedef struct ScreenResources
{
    char pad00[8];
    int file;
} ScreenResources;

extern char Shop_vtable[1];
extern void __vec_delete(void *, int, int, void (*)(void *, int), int, int);
extern void Layout_Dtor(Layout *, int);

void ShopScreen_Dtor(Shop *screen, int flags)
{
    if (!screen)
        return;
    screen->vtable = Shop_vtable;
    MenuIndicator_Release(&screen->indicator);
    ScrollBar_Release(((char *)&screen->scrollBar));
    Layout_Release(&screen->listLayout);
    Layout_Release(&screen->layout);
    ScreenResources *resources = (ScreenResources *)&g_ShopFiles;
    if (resources->file) {
        File_Free((void *)resources->file);
        resources->file = 0;
    }
    Sound_FreeBank((Sound *)g_Sound, 6);
    FileRef_Free((FileRef *)resources);
    TexBank_Free(0x130);
    ResTable_Remove(0x403);
    ResTable_Remove(0x402);
    LayoutRes_Unload(0x404);
    LayoutRes_Unload(0x403);
    ScrollBar_Dtor(((char *)&screen->scrollBar), 2);
    FileBuf_Dtor((int)((char *)&screen->text), 2);
    ShopState_Dtor(((char *)&screen->state), 2);
    Surface_Dtor(&screen->confirmIcon, 2);
    __vec_delete(screen->skillIcons, 2, sizeof(Surface), (void (*)(void *, int))Surface_Dtor, 0, 0);
    __vec_delete(screen->effectIcons, 2, sizeof(Surface), (void (*)(void *, int))Surface_Dtor, 0, 0);
    __vec_delete(screen->rowBacks, 7, sizeof(Surface), (void (*)(void *, int))Surface_Dtor, 0, 0);
    __vec_delete(screen->listIcons, 7, sizeof(Surface), (void (*)(void *, int))Surface_Dtor, 0, 0);
    __vec_delete(screen->countMarks, 7, sizeof(Surface), (void (*)(void *, int))Surface_Dtor, 0, 0);
    __vec_delete(screen->equippedMarks, 2, sizeof(Surface), (void (*)(void *, int))Surface_Dtor, 0, 0);
    __vec_delete(screen->equipIcons, 3, sizeof(Surface), (void (*)(void *, int))Surface_Dtor, 0, 0);
    Layout_Delete(&screen->listLayout, 2);
    Layout_Delete(&screen->layout, 2);
    ListCursor_Dtor(((char *)&screen->cursor2), 2);
    ListCursor_Dtor(((char *)&screen->cursor), 2);
    PopupDialog_Dtor(&screen->dialog, 2);
    FadeRect_Dtor(((char *)&screen->fade), 2);
    Layout_Dtor(&screen->indicator, 2);
    Task_Dtor((Task *)screen, 0);
    if (flags & 1)
        Mem_Free(screen);
}
}
