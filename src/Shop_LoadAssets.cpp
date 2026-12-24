#include "game/layout.h"
#include "game/panel_surface.h"
#include "game/part_id.h"
extern "C" {

struct Ref {
    int a, b;
    void *buffer, *entries;
    int entryCount;
};

struct S {
    char p[0x44];
    void *vt;
    char q[8];
    char ind[0x60];
    char fade[0x30];
    char dialog[0x130];
    char cursor[0xC], cursor2[0xC], slot[0x18];
    char l240[0x60], l2A0[0x60];
    Surface a300[3], a3F0[2], a490[7], a6C0[7], a8F0[7], aB20[2], aBC0[2], aC60;
    char seq[0x74];
    char text[0xC];
    char bar[0x90];
    int cursorPart, shopkeeper, fDC8, helpTab, repeatDelay;
    unsigned char fDD4, fDD5, itemListReady, equipListReady, confirmOpen, limitBuzzed;

    void Init(int m, unsigned char a = 1, unsigned char b = 1)
    {
        repeatDelay = m;
        fDD4 = a;
        fDD5 = b;
    }

    void Mode(int m) { repeatDelay = m; }

    void Flags(bool a, bool b)
    {
        fDD4 = a;
        fDD5 = b;
    }
};

extern int Shop_vtable[1];
extern const char s_interface_shop_shop_00_all_dat[1], s_interface_shop_shop_01_all_dat[1],
    s_interface_shop_0000_mob[1], s_interface_shop_0001_mob[1], s_interface_shop_shop_00_txb[1],
    s_interface_shop_msg_bin[1], s_interface_shop_shopList_bin[1], Shop_UpdateTopMenu_method[1];
extern Ref g_ShopFiles;
extern void *g_Sound, *g_RootTask;
extern PartId D_089BA690[2], D_089BA818[29];
extern const char *g_ShopCursorPart[1], *g_ShopHiddenParts[16];
extern int g_LayoutHidden, D_08A2933C, D_089BB8A8;
void *Task_Ctor(S *, int);
void *Layout_Ctor(void *);
void *FadeRect_Ctor(void *, unsigned int, int, int, int);
void *PopupDialog_Ctor(void *);
void *ListCursor_Ctor(void *);
void *ShopSlot_Init(void *);
void *Layout_Init(void *);
void *Surface_Ctor(void *);
void *__vec_new(void *, int, int, void *(*)(void *));
void *ShopState_Ctor(void *);
void *FileBuf_Ctor(void *);
void *ScrollBar_Ctor(void *);
int LayoutRes_Load(const char *, int, int);
int LayoutRes_CenterScripts(int);
int ResTable_Add(const char *, int);
int TexBank_Load(const char *, int, int);
int FileRef_Load(const char *, int *, int *);
void Sound_LoadBank(void *, int);
void *File_Load(const char *, int, unsigned int *, int, int, int);
void Task_AddChild(void *, S *);
void Task_SetPriority(S *, int);
void FileRef_Set(void *, int, int);
void Layout_Setup(void *, int, int, int, unsigned char, unsigned char);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_ShowPartImageNamed(void *, const char *, int);
void Layout_SetFlags(void *, int);
void Shop_SetModeImage(S *);
void Surface_SetResource(Surface *, int);
void ScrollBar_SetupEx(void *, float, float, int, int, float, int, int);
void MenuIndicator_Init(void *);
int Var_Get(int);
void Shop_PlayFirstVoice(S *);
void Shop_SetState(void *, const char *, int);
}

inline int NoAlpha(int c)
{
    return ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF);
}

inline void Setup(Surface *v, int id, int layer, int vis = 1)
{
    Surface_SetResource(v, id);
    v->priority = layer;
    v->enabled = vis;
    v->color = NoAlpha(v->color);
}

inline void SetupB(Surface *v, int id, int layer, bool vis = true)
{
    Surface_SetResource(v, id);
    v->enabled = vis;
    v->priority = layer;
    v->color = NoAlpha(v->color);
}

extern "C" void *Shop_LoadAssets(void *menuArg)
{
    S *menu = (S *)menuArg;
    Task_Ctor(menu, 0);
    menu->vt = Shop_vtable;
    Layout_Ctor(menu->ind);
    FadeRect_Ctor(menu->fade, 0xC0000000, 6, 0, 0);
    PopupDialog_Ctor(menu->dialog);
    ListCursor_Ctor(menu->cursor);
    ListCursor_Ctor(menu->cursor2);
    ShopSlot_Init(menu->slot);
    Layout_Init(menu->l240);
    Layout_Init(menu->l2A0);
    __vec_new(menu->a300, 3, 0x50, Surface_Ctor);
    __vec_new(menu->a3F0, 2, 0x50, Surface_Ctor);
    __vec_new(menu->a490, 7, 0x50, Surface_Ctor);
    __vec_new(menu->a6C0, 7, 0x50, Surface_Ctor);
    __vec_new(menu->a8F0, 7, 0x50, Surface_Ctor);
    __vec_new(menu->aB20, 2, 0x50, Surface_Ctor);
    __vec_new(menu->aBC0, 2, 0x50, Surface_Ctor);
    Surface_Ctor(&menu->aC60);
    ShopState_Ctor(menu->seq);
    FileBuf_Ctor(menu->text);
    ScrollBar_Ctor(menu->bar);
    menu->cursorPart = 0;
    menu->shopkeeper = 0;
    menu->fDC8 = 0;
    menu->helpTab = 0;
    menu->itemListReady = 0;
    menu->equipListReady = 0;
    menu->confirmOpen = 0;
    menu->limitBuzzed = 0;
    menu->repeatDelay = 4;
    menu->fDD4 = 1;
    menu->fDD5 = 1;
    if (!LayoutRes_Load(s_interface_shop_shop_00_all_dat, 0x403, 1))
        return menu;
    if (!LayoutRes_Load(s_interface_shop_shop_01_all_dat, 0x404, 1))
        return menu;
    if (!LayoutRes_CenterScripts(0x403))
        return menu;
    if (!LayoutRes_CenterScripts(0x404))
        return menu;
    if (!ResTable_Add(s_interface_shop_0000_mob, 0x402))
        return menu;
    if (!ResTable_Add(s_interface_shop_0001_mob, 0x403))
        return menu;
    if (!TexBank_Load(s_interface_shop_shop_00_txb, 0x130, 0))
        return menu;
    if (!FileRef_Load(s_interface_shop_msg_bin, &g_ShopFiles.a, &g_ShopFiles.b))
        return menu;
    Sound_LoadBank(g_Sound, 6);
    unsigned int size = 0;
    void *buf = File_Load(s_interface_shop_shopList_bin, 0, &size, -1, 0, 0);
    if (buf) {
        g_ShopFiles.buffer = buf;
        g_ShopFiles.entries = buf;
        g_ShopFiles.entryCount = size / 0x1C;
    }
    Task_AddChild(g_RootTask, menu);
    Task_SetPriority(menu, 7);
    FileRef_Set(menu->text, g_ShopFiles.a, g_ShopFiles.b);
    Layout_Setup(menu->l240, 0x403, 0x402, 0x130, 0, 1);
    Layout_Setup(menu->l2A0, 0x404, 0x403, 0x130, 0, 1);
    for (unsigned int i = 0; i < 2; i++)
        Layout_SetPartNamed(menu->l240, D_089BA690[i].name, D_089BA690[i].id);
    for (unsigned int i = 0; i < 29; i++)
        Layout_SetPartNamed(menu->l2A0, D_089BA818[i].name, D_089BA818[i].id);
    for (unsigned int i = 0; i < 1; i++)
        Layout_ShowPartImageNamed(menu->l240, g_ShopCursorPart[i], 0);
    for (unsigned int i = 0; i < 16; i++)
        Layout_ShowPartImageNamed(menu->l2A0, g_ShopHiddenParts[i], 0);
    Layout_SetFlags(menu->l240, g_LayoutHidden);
    Layout_SetFlags(menu->l240, D_08A2933C);
    Layout_SetFlags(menu->l2A0, g_LayoutHidden);
    Shop_SetModeImage(menu);
    for (int i = 0; i < 3; i++)
        Setup(&menu->a300[i], 0x1340005, 14);
    for (int i = 0; i < 2; i++)
        Setup(&menu->a3F0[i], 0x1340004, 14);
    for (int i = 0; i < 7; i++) {
        Setup(&menu->a490[i], 0x1340042, 14);
        Setup(&menu->a6C0[i], 0x1340006, 14);
        Surface *v = &menu->a8F0[i];
        SetupB(v, 0x1340058, 13);
        v->flags |= D_089BB8A8;
    }
    for (int i = 0; i < 2; i++) {
        Setup(&menu->aB20[i], 0x1340006, 14);
        Setup(&menu->aBC0[i], 0x134000E, 14);
    }
    Setup(&menu->aC60, 0x1340004, 14);
    ScrollBar_SetupEx(menu->bar, 133.0f, 133.0f, 0xFF92C928, 0xFF293E00, 0.0f, 1, 14);
    MenuIndicator_Init(menu->ind);
    menu->shopkeeper = Var_Get(1);
    Shop_PlayFirstVoice(menu);
    Shop_SetState(menu->seq, Shop_UpdateTopMenu_method, 0);
    return menu;
}
