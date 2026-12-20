#include "game/layout.h"

typedef struct {
    char data[0x50];
} Panel;

typedef struct {
    char pad00[0x44];
    void *vtable;
    char pad48[8];
    char control[0x60];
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

extern char D_08A2CAE8[1];
extern ScreenResources D_08B65598;
extern int g_Sound;
extern void func_0888CE4C(void *);
extern void func_0889CBF8(void *);
extern void Layout_Release(Layout *);
extern int File_Free(int);
extern int Sound_FreeBank(int, int);
extern void func_0880555C(ScreenResources *);
extern void TexBank_Free(int);
extern void func_088E5754(int);
extern void LayoutRes_Unload(int);
extern void __vec_delete(void *, int, int, void (*)(void *, int), int, int);
extern void Mem_Free(void *);
extern void func_0889C9E0(void *, int);
extern void func_0880559C(void *, int);
extern void func_089A3A90(void *, int);
extern void func_088B94F8(void *, int);
extern void Layout_Delete(void *, int);
extern void func_088BB8EC(void *, int);
extern void func_08873DCC(void *, int);
extern void func_088BA88C(void *, int);
extern void func_0888CD84(void *, int);
extern void List_Release(void *, int);

void ShopScreen_Dtor(PanelScreen *screen, int flags)
{
    if (!screen) return;
    screen->vtable = D_08A2CAE8;
    func_0888CE4C(screen->control);
    func_0889CBF8(screen->memberD30);
    Layout_Release(&screen->foreground);
    Layout_Release(&screen->background);
    ScreenResources *resources = &D_08B65598;
    if (resources->file) {
        File_Free(resources->file);
        resources->file = 0;
    }
    Sound_FreeBank(g_Sound, 6);
    func_0880555C(resources);
    TexBank_Free(0x130);
    func_088E5754(0x403);
    func_088E5754(0x402);
    LayoutRes_Unload(0x404);
    LayoutRes_Unload(0x403);
    func_0889C9E0(screen->memberD30, 2);
    func_0880559C(screen->memberD24, 2);
    func_089A3A90(screen->memberCB0, 2);
    func_088B94F8(&screen->panel, 2);
    __vec_delete(screen->rowBC0, 2, sizeof(Panel), func_088B94F8, 0, 0);
    __vec_delete(screen->rowB20, 2, sizeof(Panel), func_088B94F8, 0, 0);
    __vec_delete(screen->row8F0, 7, sizeof(Panel), func_088B94F8, 0, 0);
    __vec_delete(screen->row6C0, 7, sizeof(Panel), func_088B94F8, 0, 0);
    __vec_delete(screen->row490, 7, sizeof(Panel), func_088B94F8, 0, 0);
    __vec_delete(screen->row3F0, 2, sizeof(Panel), func_088B94F8, 0, 0);
    __vec_delete(screen->row300, 3, sizeof(Panel), func_088B94F8, 0, 0);
    Layout_Delete(&screen->foreground, 2);
    Layout_Delete(&screen->background, 2);
    func_088BB8EC(screen->member21C, 2);
    func_088BB8EC(screen->member210, 2);
    func_08873DCC(screen->memberE0, 2);
    func_088BA88C(screen->memberB0, 2);
    func_0888CD84(screen->control, 2);
    List_Release(screen, 0);
    if (flags & 1) Mem_Free(screen);
}
