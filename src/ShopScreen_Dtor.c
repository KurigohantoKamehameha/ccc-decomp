#include "game/funcs.h"
#include "game/layout.h"
#include "game/shop.h"
typedef struct {
    char pad00[8];
    int file;
} ScreenResources;

extern char Shop_vtable[1];
extern ScreenResources g_ShopFiles;
extern int g_Sound;
extern void MenuIndicator_Release(void *);
extern void ScrollBar_Release(void *);
extern void FileRef_Free(ScreenResources *);
extern void ResTable_Remove(int);
extern void __vec_delete(void *, int, int, void (*)(void *, int), int, int);
extern void ScrollBar_Dtor(void *, int);
extern void FileBuf_Dtor(void *, int);
extern void ShopState_Dtor(void *, int);
extern void Surface_Dtor(void *, int);
extern void ListCursor_Dtor(void *, int);
extern void PopupDialog_Dtor(void *, int);
extern void FadeRect_Dtor(void *, int);
extern void Layout_Dtor(Layout *, int);

void ShopScreen_Dtor(Shop *screen, int flags)
{
    if (!screen) return;
    screen->vtable = Shop_vtable;
    MenuIndicator_Release(&screen->indicator);
    ScrollBar_Release(((char *)&screen->scrollBar));
    Layout_Release(&screen->layout2A0);
    Layout_Release(&screen->layout);
    ScreenResources *resources = &g_ShopFiles;
    if (resources->file) {
        File_Free(resources->file);
        resources->file = 0;
    }
    Sound_FreeBank(g_Sound, 6);
    FileRef_Free(resources);
    TexBank_Free(0x130);
    ResTable_Remove(0x403);
    ResTable_Remove(0x402);
    LayoutRes_Unload(0x404);
    LayoutRes_Unload(0x403);
    ScrollBar_Dtor(((char *)&screen->scrollBar), 2);
    FileBuf_Dtor(((char *)&screen->text), 2);
    ShopState_Dtor(((char *)&screen->state), 2);
    Surface_Dtor(&screen->surfaceC60, 2);
    __vec_delete(screen->surfacesBC0, 2, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->surfacesB20, 2, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->surfaces8F0, 7, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->surfaces6C0, 7, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->surfaces490, 7, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->surfaces3F0, 2, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->surfaces300, 3, sizeof(Surface), Surface_Dtor, 0, 0);
    Layout_Delete(&screen->layout2A0, 2);
    Layout_Delete(&screen->layout, 2);
    ListCursor_Dtor(((char *)&screen->cursor2), 2);
    ListCursor_Dtor(((char *)&screen->cursor), 2);
    PopupDialog_Dtor(((char *)&screen->dialog), 2);
    FadeRect_Dtor(((char *)&screen->fade), 2);
    Layout_Dtor(&screen->indicator, 2);
    List_Release(screen, 0);
    if (flags & 1) Mem_Free(screen);
}
