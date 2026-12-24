#include "game/funcs.h"
#include "game/layout.h"

typedef struct {
    char data[0x50];
} Panel;

typedef struct {
    char pad00[0x44];
    void *vtable;
    char pad48[8];
    Layout control;
    char memberB0[0x30];
    char memberE0[0x130];
    char member210[0xC];
    char member21C[0x24];
    Layout background;
    Layout foreground;
    Panel row300[3];
    Panel row3F0[2];
    Panel row490[7];
    Panel row6C0[7];
    Panel row8F0[7];
    Panel rowB20[2];
    Panel rowBC0[2];
    Panel panel;
    char memberCB0[0x74];
    char memberD24[0xC];
    char memberD30[1];
} PanelScreen;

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

void ShopScreen_Dtor(PanelScreen *screen, int flags)
{
    if (!screen) return;
    screen->vtable = Shop_vtable;
    MenuIndicator_Release(&screen->control);
    ScrollBar_Release(screen->memberD30);
    Layout_Release(&screen->foreground);
    Layout_Release(&screen->background);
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
    ScrollBar_Dtor(screen->memberD30, 2);
    FileBuf_Dtor(screen->memberD24, 2);
    ShopState_Dtor(screen->memberCB0, 2);
    Surface_Dtor(&screen->panel, 2);
    __vec_delete(screen->rowBC0, 2, sizeof(Panel), Surface_Dtor, 0, 0);
    __vec_delete(screen->rowB20, 2, sizeof(Panel), Surface_Dtor, 0, 0);
    __vec_delete(screen->row8F0, 7, sizeof(Panel), Surface_Dtor, 0, 0);
    __vec_delete(screen->row6C0, 7, sizeof(Panel), Surface_Dtor, 0, 0);
    __vec_delete(screen->row490, 7, sizeof(Panel), Surface_Dtor, 0, 0);
    __vec_delete(screen->row3F0, 2, sizeof(Panel), Surface_Dtor, 0, 0);
    __vec_delete(screen->row300, 3, sizeof(Panel), Surface_Dtor, 0, 0);
    Layout_Delete(&screen->foreground, 2);
    Layout_Delete(&screen->background, 2);
    ListCursor_Dtor(screen->member21C, 2);
    ListCursor_Dtor(screen->member210, 2);
    PopupDialog_Dtor(screen->memberE0, 2);
    FadeRect_Dtor(screen->memberB0, 2);
    Layout_Dtor(&screen->control, 2);
    List_Release(screen, 0);
    if (flags & 1) Mem_Free(screen);
}
