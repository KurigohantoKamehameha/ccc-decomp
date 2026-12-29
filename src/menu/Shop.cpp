#include "game/shop.h"
#include "game/byte_flag.h"
#include "game/chara_ids.h"
#include "game/chunk_funcs.h"
#include "game/day_result_globals.h"
#include "game/dungeon_menu_globals.h"
#include "game/equip_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/field_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flags.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/libc_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/number_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/part_id.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/scroll_bar_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/shop_funcs.h"
#include "game/shop_global_funcs.h"
#include "game/shop_globals.h"
#include "game/shop_panel_funcs.h"
#include "game/shop_request.h"
#include "game/shop_slot_funcs.h"
#include "game/shop_state_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/story_vars.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/var_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern const char *g_ShopShar32x3214Part;
extern int g_ShopBgParts[3];
extern int g_ShopMenuFontParts[3];
extern const char *g_ShopItemListShopTtl01Part;
extern const char *g_ShopItemListShopCgr03Part;
extern const char *g_ShopEquipListShopTtl01Part;
extern const char *g_ShopEquipListShopCgr03Part;
extern int g_ShopVoices3[1];
extern const char *g_ShopCenteredTextFont01Part;
extern const char *g_ShopCenteredTextFont02Part;
extern const char *g_ShopFont03Part;
extern void Layout_DrawTextNamed(
    Layout *, const char *, const Size2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned char);
extern const char *g_ShopSharNo0107Part;
extern const char *g_ShopSharNo0106Part;
extern const char *g_ShopEqpHelp01Part;
extern PartId D_089BA690[2];
extern PartId D_089BA818[29];
extern const char *g_ShopCursorPart[1];
extern const char *g_ShopHiddenParts[16];
void *__vec_new(void *, int, int, void *(*)(void *));
void *ShopState_Ctor(void *);
int LayoutRes_Load(const char *, int, int);
extern const char *g_ShopShopTtl00Part;
extern const char *g_ShopItemListSharPpt03Part;
extern const char *g_ShopItemListItemIcon03Part;
extern const char *g_ShopItemListSharNo0108Part;
extern const char *g_ShopItemListSharCsr03Part2;
extern const char *g_ShopItemListFont06Part;
extern const char *g_ShopItemListSharNo0108Part2;
extern const char *g_ShopItemListSharCsr03Part3;
extern const char *g_ShopItemListFont06Part2;
Pos2W Vfpu_Vec2Add(const Pos2W *, const Pos2W *);
extern const char *g_ShopEquipListSharPpt03Part;
extern const char *g_ShopEquipListItemIcon03Part;
extern const char *g_ShopEquipListSharNo0108Part;
extern const char *g_ShopEquipListSharCsr03Part;
extern const char *g_ShopEquipListFont06Part;
extern const char *g_ShopEquipListSharNo0108Part2;
extern const char *g_ShopEquipListSharCsr03Part2;
extern const char *g_ShopEquipListFont06Part2;
int __record_needed_destruction(int *, int *);
extern int g_ShopGlobalDtorNode;
extern char s_pack_shop[1], s_pack_shop_pak[];
extern const ScreenStateFunc Shop_UpdateTopMenu_method, Shop_UpdateCategoryMenu_method, Shop_UpdateItemList_method,
    Shop_UpdateEquipList_method;
extern const char s_interface_shop_shop_00_all_dat[1], s_interface_shop_shop_01_all_dat[1],
    s_interface_shop_0000_mob[1], s_interface_shop_0001_mob[1], s_interface_shop_shop_00_txb[1],
    s_interface_shop_msg_bin[1], s_interface_shop_shopList_bin[1], s_shar_32x32_00_6[1];
}

int Shop_RequestPack(void)
{
    g_ShopFiles.text.data = 0;
    g_ShopFiles.text.size = 0;
    g_ShopFiles.stockFile = 0;
    g_ShopFiles.stock = 0;
    g_ShopFiles.stockCount = 0;
    Pak_Request(s_pack_shop, 0, -1, 0, 0);
    return 1;
}

void Shop_ReleasePack(void)
{
    Pak_ReleaseByName((int)(&s_pack_shop_pak));
    Pak_Release((int)(&s_pack_shop_pak));
}

int Shop_Open(void)
{
    int temp_a1;
    int temp_v0;
    int var_s1;

    if (g_Shop == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        Field_RunScript(2);
        var_s1 = 0;
        temp_v0 = (int)(Mem_New(0xDE0));
        if (temp_v0 != 0) {
            Shop_LoadAssets((void *)temp_v0);
            var_s1 = temp_v0;
        }
        g_Shop = (Shop *)var_s1;
    }
    return g_Shop != 0;
}

void Shop_Close(void)
{
    if (g_Shop) {
        g_Shop->done = 1;
        g_Shop = 0;
    }
    Field_RunScript(0);
    g_GameState.flags &= ~GAME_SCREEN_OPEN;
}

int Shop_GetInstance(void)
{
    return (int)g_Shop;
}

struct Menu {
    char pad[0x50];
    Layout icons;
    char widget[0x30];
    char list[0x160];
    Layout first;
    Layout second;
    char gap300[0x9B0];
    char sequence[0x14];

    struct Control {
        char pad[0x59];
        unsigned char active;
    } control;

    char gapD1E[0x12];
    char label[0x90];
    const char *part;

    void tint(LayoutColor color)
    {
        for (int i = 0; i < icons.partCount; ++i)
            Layout_SetPartColor(&icons, i, color);
    }
};

void Shop_Update(Menu *menu)
{
    Shop_CallState(menu->sequence, menu);
    FadeRect_Update((Rect *)menu->widget);
    Layout_Update(&menu->first);
    Layout_Update(&menu->second);
    PopupDialog_Update((SvtSelect *)menu->list);
    LayoutColor label = Layout_GetPartColorNamed(&menu->second, g_ShopShar32x3214Part);
    ScrollBar_SetAlphaFromColor((ScrollBar *)menu->label, label.word);
    Pos2 anchor(0.0f, 0.0f);
    Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, g_ShopShar32x3214Part), (Vec2 *)&anchor);
    ScrollBar_SetPos(menu->label, &anchor);
    ScrollBar_Update((BarData *)menu->label);

    Pos2 pos(0.0f, 0.0f);
    LayoutColor color;
    color.word = 0;
    if (Shop_IsState((ScreenState *)menu->sequence, Shop_UpdateTopMenu_method) ||
        Shop_IsState((ScreenState *)menu->sequence, Shop_UpdateCategoryMenu_method)) {
        Layout_GetPartPos(&menu->first, Layout_FindPart(&menu->first, menu->part), (Vec2 *)&pos);
        color = Layout_GetPartColorNamed(&menu->first, menu->part);
    } else if (Shop_IsState((ScreenState *)menu->sequence, Shop_UpdateItemList_method) ||
               Shop_IsState((ScreenState *)menu->sequence, Shop_UpdateEquipList_method)) {
        Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, menu->part), (Vec2 *)&pos);
        pos.x -= 1.0f;
        color = Layout_GetPartColorNamed(&menu->second, menu->part);
    }
    Layout_SetAllPartOffsets(&menu->icons, (const Vec2 *)&pos);
    MenuIndicator_Update(&menu->icons);
    menu->tint(color);
    Menu::Control *control = &menu->control;
    if (control->active == 1)
        Shop_Close();
}

typedef struct SelectNextSelection {
    int current;
} SelectNextSelection;

static inline void SelectNextBindPart(Shop *shop, const int *ids, int slot, int index)
{
    int id = ids[index];
    int a = Layout_FindPart(&shop->layout, (const char *)ids[slot]);
    int b = Layout_FindPart(&shop->layout, (const char *)id);
    Layout_BindSwapX(&shop->layout, a, b);
}

void Shop_SelectNext(Shop *shop)
{
    SelectNextSelection *selection = ((SelectNextSelection *)&shop->params);
    int current = selection->current;
    int candidate = current + 1;
    int next = 0;
    if (candidate < 3)
        next = candidate;
    Layout_ResetParts(&shop->layout);
    if (current == 1) {
        SelectNextBindPart(shop, g_ShopBgParts, 1, next);
        SelectNextBindPart(shop, g_ShopBgParts, 0, current);
        SelectNextBindPart(shop, g_ShopMenuFontParts, 1, next);
        SelectNextBindPart(shop, g_ShopMenuFontParts, 0, current);
    } else {
        SelectNextBindPart(shop, g_ShopBgParts, 0, current);
        SelectNextBindPart(shop, g_ShopBgParts, 1, next);
        SelectNextBindPart(shop, g_ShopMenuFontParts, 0, current);
        SelectNextBindPart(shop, g_ShopMenuFontParts, 1, next);
    }
}

typedef struct SelectPrevSelection {
    int current;
} SelectPrevSelection;

static inline void SelectPrevBindPart(Shop *shop, const int *ids, int slot, int index)
{
    int id = ids[index];
    int a = Layout_FindPart(&shop->layout, (const char *)ids[slot]);
    int b = Layout_FindPart(&shop->layout, (const char *)id);
    Layout_BindSwapX(&shop->layout, a, b);
}

void Shop_SelectPrev(Shop *shop)
{
    SelectPrevSelection *selection = ((SelectPrevSelection *)&shop->params);
    int current = selection->current;
    int candidate = current - 1;
    int next = 2;
    if (candidate >= 0)
        next = candidate;
    Layout_ResetParts(&shop->layout);
    if (current == 2) {
        SelectPrevBindPart(shop, g_ShopBgParts, 1, current);
        SelectPrevBindPart(shop, g_ShopBgParts, 0, next);
        SelectPrevBindPart(shop, g_ShopMenuFontParts, 1, current);
        SelectPrevBindPart(shop, g_ShopMenuFontParts, 0, next);
    } else {
        SelectPrevBindPart(shop, g_ShopBgParts, 0, next);
        SelectPrevBindPart(shop, g_ShopBgParts, 1, current);
        SelectPrevBindPart(shop, g_ShopMenuFontParts, 0, next);
        SelectPrevBindPart(shop, g_ShopMenuFontParts, 1, current);
    }
}

struct R {
    int a, b, c, d;
    int e[3];
};

int Shop_CountOwnedItems(Shop *shop)
{
    struct R *list = (R *)g_ShopFiles.stock;
    int n = g_ShopFiles.stockCount;
    int i;
    int c = 0;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(shop, i) && Item_Find(list[i].a, list[i].b))
            c++;
    }
    return c;
}

int Shop_CountOwnedEquips(Shop *shop)
{
    struct R *list = (R *)g_ShopFiles.stock;
    int n = g_ShopFiles.stockCount;
    int i;
    int c = 0;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(shop, i) && Equip_Find(list[i].a, list[i].b))
            c++;
    }
    return c;
}

typedef struct E {
    int kind, id;
    char p[0x14];
} E;

void *Shop_GetItemAt(Shop *cat, int n)
{
    int count = g_ShopFiles.stockCount;
    E *e = (E *)g_ShopFiles.stock;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (Shop_IsEntryAvailable(cat, i)) {
            void *r = Item_Find(e[i].kind, e[i].id);
            if (r) {
                if (k == n)
                    return r;
                k++;
            }
        }
    }
    return 0;
}

void *Shop_GetEquipAt(Shop *cat, int n)
{
    int count = g_ShopFiles.stockCount;
    E *e = (E *)g_ShopFiles.stock;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (Shop_IsEntryAvailable(cat, i)) {
            void *r = Equip_Find(e[i].kind, e[i].id);
            if (r) {
                if (k == n)
                    return r;
                k++;
            }
        }
    }
    return 0;
}

struct IsEntryAvailableE {
    char p[0x10];
    short no[2], yes[2], var, value;
};

int Shop_IsEntryAvailable(void *self, int index)
{
    int count = g_ShopFiles.stockCount;
    IsEntryAvailableE *stock = (IsEntryAvailableE *)g_ShopFiles.stock;
    if (index < 0 || index >= count)
        return 0;
    IsEntryAvailableE *p = &stock[index];
    int total = 0;
    int on = 0;
    for (unsigned int i = 0; i < 2; i++) {
        if (p->yes[i] >= 0) {
            if (Flag_Get(p->yes[i]))
                on++;
            total++;
        }
    }
    if (total) {
        if (on == total)
            return 0;
    }
    if (p->var >= 0) {
        if (Var_Get(p->var) != p->value)
            return 0;
    }
    {
        total = 0;
        int on = 0;
        for (unsigned int i = 0; i < 2; i++) {
            if (p->no[i] >= 0) {
                if (Flag_Get(p->no[i]))
                    on++;
                total++;
            }
        }
        if (total)
            return on == total;
        return 1;
    }
}

int Shop_IsItemEntryKind2(Shop *shop, ItemParam *item)
{
    struct R *list = (R *)g_ShopFiles.stock;
    int n = g_ShopFiles.stockCount;
    int i;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(shop, i)) {
            struct R *r = &list[i];
            if (Item_Find(r->a, r->b) == item)
                return r->d == 2;
        }
    }
    return 0;
}

inline void SetBar(Shop *shop, int n)
{
    ScrollBar_SetupEx(&shop->scrollBar, 133.0f, n * 19.0f, 0xFF92C928, n, 0xFF293E00, 1, 14);
}

void Shop_SetupItemList(Shop *shop, int motion)
{
    shop->itemListReady = 0;
    Layout_SetFlags(&shop->layout, (unsigned int)g_LayoutHidden);
    Layout_ClearFlags(&shop->listLayout, (unsigned int)g_LayoutHidden);
    Layout_PlayMotion(&shop->listLayout, motion, 1, 0);
    ShopParams st = shop->params;
    ListCursor_Reset(&shop->cursor);
    st.scroll = 0;
    st.row = 0;
    int a = 0x130002D, b = 0x130001D;
    if (*(int *)&st == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(&shop->listLayout, g_ShopItemListShopTtl01Part, a);
    Layout_SetPartNamed(&shop->listLayout, g_ShopItemListShopCgr03Part, b);
    Vec2A p;
    p.y = st.row * 19.0f;
    p.x = 0;
    Vec2A *w = &p;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)w);
    shop->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopItemListSharCsr03Part, (const Vec2 *)&p);
    if (st.selling == 0) {
        SetBar(shop, Shop_CountOwnedItems(shop));
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x1300027);
    } else if (st.selling == 1) {
        SetBar(shop, Item_CountOwned());
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(((char *)&shop->state), &st);
}

void Shop_SetupEquipList(Shop *shop, int motion)
{
    shop->equipListReady = 0;
    Layout_SetFlags(&shop->layout, (unsigned int)g_LayoutHidden);
    Layout_ClearFlags(&shop->listLayout, (unsigned int)g_LayoutHidden);
    Layout_PlayMotion(&shop->listLayout, motion, 1, 0);
    int a = 0x130002D, b = 0x130001D;
    ShopParams st = shop->params;
    ListCursor_Reset(&shop->cursor2);
    st.scroll = 0;
    st.row = 0;
    if (*(int *)&st == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(&shop->listLayout, g_ShopEquipListShopTtl01Part, a);
    Layout_SetPartNamed(&shop->listLayout, g_ShopEquipListShopCgr03Part, b);
    Vec2A p;
    p.y = st.row * 19.0f;
    p.x = 0;
    Vec2A *w = &p;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)w);
    shop->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopItemListSharCsr03Part, (const Vec2 *)&p);
    if (*(int *)&st == 0) {
        SetBar(shop, Shop_CountOwnedEquips(shop));
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x1300027);
    } else if (*(int *)&st == 1) {
        SetBar(shop, Equip_CountOwnedAll());
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(((char *)&shop->state), &st);
}

void Shop_UpdateCount(Shop *shop, int have, int price, int x, int y)
{
    ShopParams st = shop->params;
    int max = 1;
    if (st.selling == 0) {
        max = 99 - have;
        if (Shop_GetSoldOutFlag(x, y) >= 0)
            max = 1;
    } else if (st.selling == 1)
        max = have;
    if (max != 1) {
        int d = 0;
        if (MenuInput_IsUpRepeat(0))
            d = 1;
        else if (MenuInput_IsLeftRepeat(0))
            d = 10;
        else if (MenuInput_IsDownRepeat(0))
            d = -1;
        else if (MenuInput_IsRightRepeat(0))
            d = -10;
        if (d > 0) {
            int n = st.quantity + d;
            st.quantity = n;
            int cost = price * st.quantity;
            int left = 0;
            if (st.selling == 0)
                left = g_Save.money - cost;
            if (max < n || left < 0) {
                st.quantity = max;
                if (!shop->limitBuzzed) {
                    Se_Play(SE_REFUSED);
                    shop->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                shop->limitBuzzed = 0;
            }
        } else if (d < 0) {
            int n = st.quantity + d;
            st.quantity = n;
            if (n <= 0) {
                st.quantity = 1;
                if (!shop->limitBuzzed) {
                    Se_Play(SE_REFUSED);
                    shop->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                shop->limitBuzzed = 0;
            }
        }
        Shop_SetParam(((char *)&shop->state), &st);
    }
}

inline unsigned short rnd()
{
    unsigned int s = (rand() * 0x343FD) + 0x269EC3;
    return (s >> 16) & 0x7FFF;
}

void Shop_PlayRandomVoice3(Shop *shop)
{
    unsigned int i = rnd() % 3u;
    int resume = 0;
    Sound_PlayVoice(g_Sound, g_ShopVoices3[i], 1, resume, 0, 0x7F);
}

extern char g_ShopVoices5[1];

void Shop_PlayRandomVoice5(Shop *shop)
{
    unsigned int new_var;
    int iVar1;
    iVar1 = rand();
    new_var = 0;
    Sound_PlayVoice(g_Sound,
        *((unsigned int *)((((((((iVar1 * 0x343fd) + 0x269ec3U) >> 0x10) & 0x7fff) & 0xFFFF) % 5) * 4) +
                           ((int)g_ShopVoices5))),
        1, new_var, 0, 0x7f);
}

void Shop_PlayCharacterVoice(Shop *shop)
{
    int id = 0x2A61;
    int z = 0;
    if (g_Save.servantId == CHARA_GILGAMESH)
        id = 0x2A62;
    Sound_PlayVoice(g_Sound, (int)((char *)id), 1, z, 0, 0x7F);
}

void Shop_PlayCategoryVoice(Shop *shop)
{
    int id = -1;
    switch (shop->shopkeeper) {
    case 1:
        id = 0x2A63;
        break;
    case 2:
        id = 0x2A64;
        break;
    case 3:
        id = 0x2A65;
        break;
    case 4:
        id = 0x2A66;
        break;
    case 5:
        id = 0x2A67;
        break;
    case 6:
        id = 0x2A68;
        break;
    case 7:
        if (!Flag_Get(0x58B))
            id = 0x2A6A;
        else
            id = 0x2A69;
        break;
    }
    if (id >= 0) {
        int z = 0;
        Sound_PlayVoice(g_Sound, (int)((char *)id), 1, z, 0, 0x7F);
    }
}

struct __attribute__((aligned(16))) DigitSize {
    float width;
    float height;
};

// namespace

static inline DigitSize CounterDigitSize()
{
    DigitSize size;
    size.width = g_SmallDigitWidth;
    size.height = D_089B85DC;
    return size;
}

void Shop_DrawCounter(void *, const Vec2 *position, int number, int layer)
{
    if (number >= 0) {
        DigitSize size = CounterDigitSize();
        Number_DrawEx((int *)g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}

struct Pick {
    int pad[2];
    int side;
};

void Shop_DrawCenteredText(Shop *shop)
{
    Pick *pick = ((Pick *)&shop->params);
    Pos2 offset(0.0f, 0.0f);
    const char *text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 7));
    offset.x = -(Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->listLayout, g_ShopCenteredTextFont01Part, (const Size2 *)&g_LayoutTextScale, text,
        &offset, 0, 3, 0xFFFFFFFF, 0);
    text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 9));
    offset.x = -(Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->listLayout, g_ShopFont03Part, (const Size2 *)&g_LayoutTextScale, text, &offset, 0, 3,
        pick->side == 1 ? 0xFF48300D : 0xFFA3B33E, 1);
    text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 8));
    Layout_DrawTextNamed(&shop->listLayout, g_ShopCenteredTextFont02Part, (const Size2 *)&g_LayoutTextScale, text,
        &offset, 0, 3, pick->side == 0 ? 0xFF48300D : 0xFFA3B33E, 1);
}

void Shop_DrawConfirm(Shop *shop)
{
    shop->confirmIcon.flags |= g_SurfaceHidden;
    if (shop->confirmOpen) {
        if (Shop_IsState(&shop->state, Shop_UpdateItemList_method))
            Shop_DrawItemConfirm((ShopMenu *)shop);
        else if (Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
            Shop_DrawEquipConfirm((ShopMenu *)shop);
    }
}

struct ShopItem {
    int id, kind;
    char name[0x54];
    int buyPrice, sellPrice;
};

void Shop_DrawItemConfirm(ShopMenu *menu)
{
    ShopRequest request = menu->request;
    ShopItem *entry = 0;
    int count = 0;
    Item_FindOwned(request.item, request.kind, (const ItemParam **)&entry, &count);
    if (entry) {
        int total = 0;
        int balance = 0;
        int message = 0;
        if (request.selling == 0) {
            total = entry->buyPrice * request.quantity;
            balance = g_Save.money - total;
            message = 5;
        } else {
            total = entry->sellPrice * request.quantity;
            balance = g_Save.money + total;
            message = 6;
        }
        Shop_DrawConfirmText((Shop *)menu, request.quantity, count, total, balance, message, entry->name);
    }
}

struct ShopEquipment {
    int id, kind;
    char name[0x48];
    int buyPrice, sellPrice;
};

void Shop_DrawEquipConfirm(ShopMenu *menu)
{
    ShopRequest request = menu->request;
    ShopEquipment *entry = 0;
    int count = 0;
    Equip_FindOwned(request.item, request.kind, (const EquipParam **)&entry, &count);
    if (entry) {
        if (Equip_IsEquipped((EquipEntry *)entry) && request.selling == 1)
            --count;
        int total = 0;
        int balance = 0;
        int message = 0;
        if (request.selling == 0) {
            total = entry->buyPrice * request.quantity;
            balance = g_Save.money - total;
            message = 5;
        } else {
            total = entry->sellPrice * request.quantity;
            balance = g_Save.money + total;
            message = 6;
        }
        Shop_DrawConfirmText((Shop *)menu, request.quantity, count, total, balance, message, entry->name);
    }
}

inline Pos2 Size()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawMoney(Shop *menu)
{
    Pos2 size;
    Layout *lay = (Layout *)((char *)&menu->listLayout);
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart(lay, g_ShopSharNo0107Part), (Vec2 *)&pos);
    pos.x -= 7.0f * g_DigitWidth + g_DigitWidth;
    pos.x -= 3.0f;
    pos.y -= 2.0f;
    LayoutColor c = Layout_GetPartColorNamed(lay, g_ShopSharNo0107Part);
    int money = g_Save.money;
    Number_DrawEx(
        (int *)g_ShopDigitImages, (Vec2A *)(&(size = Size())), (Vec2A *)&pos, money, 6, 1, c.word, 1, 15, 0, 0);
}

struct St {
    int mode;
    int a[3];
    int row, top;
};

struct Item {
    int id, kind;
};

inline Pos2W DrawOwnedCountSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawOwnedCount(Shop *shop)
{
    Pos2W size;
    St *st = ((St *)&shop->params);
    int idx = st->row + st->top;
    int number = 0;
    int a = Shop_IsState(&shop->state, Shop_UpdateItemList_method);
    int b = Shop_IsState(&shop->state, Shop_UpdateEquipList_method);
    if (st->mode == 0) {
        if (a) {
            Item *it = (Item *)Shop_GetItemAt(shop, idx);
            int id = -1, kind = -1;
            if (it) {
                id = it->id;
                kind = it->kind;
            }
            Item_FindOwned(id, kind, (const ItemParam **)&it, &number);
        } else if (b) {
            Item *it = (Item *)Shop_GetEquipAt(shop, idx);
            int id = -1, kind = -1;
            if (it) {
                id = it->id;
                kind = it->kind;
            }
            Equip_FindOwned(id, kind, (const EquipParam **)&it, &number);
        }
    } else if (st->mode == 1) {
        if (a) {
            Item *it = 0;
            Item_GetOwned(idx, (const ItemParam **)&it, &number);
        } else if (b) {
            Item *it = 0;
            Equip_GetOwned(idx, (const EquipParam **)&it, (int)&number);
        }
    }
    Layout *lay = &shop->listLayout;
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart(lay, g_ShopSharNo0106Part), (Vec2 *)&pos);
    pos.x += g_DigitWidth;
    pos.x += 3.0f;
    pos.y -= 2.0f;
    LayoutColor c = Layout_GetPartColorNamed(lay, g_ShopSharNo0106Part);
    Number_DrawEx((int *)g_ShopDigitImages, (Vec2A *)(&(size = DrawOwnedCountSize())), (Vec2A *)&pos, number, 1, 1,
        c.word, 1, 15, 0, 0);
}

void Shop_SetModeImage(Shop *shop)
{
    Layout *layout = &shop->listLayout;
    if (shop->helpTab == 0) {
        Layout_SetPartNamed(layout, g_ShopEqpHelp01Part, 0x1300007);
        return;
    }
    Layout_SetPartNamed(layout, g_ShopEqpHelp01Part, 0x1300008);
}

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

inline int NoAlpha(int c)
{
    return ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF);
}

inline void Setup(Surface *surface, int id, int layer, int vis = 1)
{
    Surface_SetResource(surface, id);
    surface->priority = layer;
    surface->enabled = vis;
    surface->color = NoAlpha(surface->color);
}

inline void SetupB(Surface *surface, int id, int layer, bool vis = true)
{
    Surface_SetResource(surface, id);
    surface->enabled = vis;
    surface->priority = layer;
    surface->color = NoAlpha(surface->color);
}

void *Shop_LoadAssets(void *menuArg)
{
    S *menu = (S *)menuArg;
    Task_Ctor((Task *)menu, 0);
    menu->vt = Shop_vtable;
    Layout_Ctor((Layout *)menu->ind);
    FadeRect_Ctor((FadeRect *)menu->fade, 0xC0000000, 6, 0, 0);
    PopupDialog_Ctor((PopupDialog *)menu->dialog);
    ListCursor_Ctor(menu->cursor);
    ListCursor_Ctor(menu->cursor2);
    ShopSlot_Init((ShopSlot *)menu->slot);
    Layout_Init((Layout *)menu->l240);
    Layout_Init((Layout *)menu->l2A0);
    __vec_new(menu->a300, 3, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(menu->a3F0, 2, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(menu->a490, 7, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(menu->a6C0, 7, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(menu->a8F0, 7, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(menu->aB20, 2, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(menu->aBC0, 2, 0x50, (void *(*)(void *))Surface_Ctor);
    Surface_Ctor(&menu->aC60);
    ShopState_Ctor(menu->seq);
    FileBuf_Ctor((FileRef *)menu->text);
    ScrollBar_Ctor((ScrollBar *)menu->bar);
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
    if (!TexBank_Load((char *)s_interface_shop_shop_00_txb, 0x130, 0))
        return menu;
    if (!FileRef_Load(
            (int)s_interface_shop_msg_bin, (FileRef *)&(*(int *)&g_ShopFiles.text.data), (int)&g_ShopFiles.text.size))
        return menu;
    Sound_LoadBank((Sound *)g_Sound, 6);
    unsigned int size = 0;
    void *buf = File_Load(s_interface_shop_shopList_bin, 0, (int *)&size, -1, 0, 0);
    if (buf) {
        g_ShopFiles.stockFile = buf;
        g_ShopFiles.stock = (ShopStock *)buf;
        g_ShopFiles.stockCount = size / 0x1C;
    }
    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    FileRef_Set((PopupDialog *)menu->text, (*(int *)&g_ShopFiles.text.data), g_ShopFiles.text.size);
    Layout_Setup((Layout *)menu->l240, 0x403, 0x402, 0x130, 0, 1);
    Layout_Setup((Layout *)menu->l2A0, 0x404, 0x403, 0x130, 0, 1);
    for (unsigned int i = 0; i < 2; i++)
        Layout_SetPartNamed((Layout *)menu->l240, D_089BA690[i].name, D_089BA690[i].id);
    for (unsigned int i = 0; i < 29; i++)
        Layout_SetPartNamed((Layout *)menu->l2A0, D_089BA818[i].name, D_089BA818[i].id);
    for (unsigned int i = 0; i < 1; i++)
        Layout_ShowPartImageNamed((Layout *)menu->l240, g_ShopCursorPart[i], 0);
    for (unsigned int i = 0; i < 16; i++)
        Layout_ShowPartImageNamed((Layout *)menu->l2A0, g_ShopHiddenParts[i], 0);
    Layout_SetFlags((Layout *)menu->l240, g_LayoutHidden);
    Layout_SetFlags((Layout *)menu->l240, D_08A2933C);
    Layout_SetFlags((Layout *)menu->l2A0, g_LayoutHidden);
    Shop_SetModeImage((Shop *)menu);
    for (int i = 0; i < 3; i++)
        Setup(&menu->a300[i], 0x1340005, 14);
    for (int i = 0; i < 2; i++)
        Setup(&menu->a3F0[i], 0x1340004, 14);
    for (int i = 0; i < 7; i++) {
        Setup(&menu->a490[i], 0x1340042, 14);
        Setup(&menu->a6C0[i], 0x1340006, 14);
        Surface *surface = &menu->a8F0[i];
        SetupB(surface, 0x1340058, 13);
        surface->flags |= D_089BB8A8;
    }
    for (int i = 0; i < 2; i++) {
        Setup(&menu->aB20[i], 0x1340006, 14);
        Setup(&menu->aBC0[i], 0x134000E, 14);
    }
    Setup(&menu->aC60, 0x1340004, 14);
    ScrollBar_SetupEx((ScrollBar *)menu->bar, 133.0f, 133.0f, 0xFF92C928, 0.0f, 0xFF293E00, 1, 14);
    MenuIndicator_Init((Layout *)menu->ind);
    menu->shopkeeper = Var_Get(VAR_CHAPTER);
    Shop_PlayFirstVoice((Shop *)menu);
    Shop_SetState((ScreenState *)menu->seq, Shop_UpdateTopMenu_method, 0);
    return menu;
}

inline void Leave(Shop *shop)
{
    Shop_SetPhase(&shop->state, 3);
    Layout_PlayMotion(&shop->layout, 8, 1, 0);
    Shop_SelectNext(shop);
}

void Shop_UpdateTopMenu(Shop *shop)
{
    switch (shop->state.phase) {
    case 0:
        Layout_SetPartNamed(&shop->layout, g_ShopShopCgr02Part, 0x130001C);
        Layout_ClearFlags(&shop->layout, g_LayoutHidden);
        Layout_SetFlags(&shop->listLayout, g_LayoutHidden);
        Layout_ResetParts(&shop->layout);
        ShopParams r = shop->params;
        if (Shop_IsPrevState(&shop->state, Shop_UpdateCategoryMenu_method)) {
            Layout_PlayMotion(&shop->layout, 3, 1, 0);
            Shop_SetPhase(&shop->state, 1);
        } else {
            Layout_ClearFlags(&shop->layout, g_LayoutHidden);
            Layout_PlayMotion(&shop->layout, 0, 1, 0);
            r.selling = 0;
            r.menuRow = 0;
            r.f58 = 0;
            Shop_SetPhase(&shop->state, 1);
            FadeRect_FadeIn(&shop->fade);
        }
        Shop_SetParam(&shop->state, &r);
        Pos2 p(0.0f, r.selling * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&p);
        shop->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&p);
        break;
    case 1:
        if (Layout_GetFrame(&shop->layout) == 11)
            Shop_SelectNext(shop);
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 2);
        break;
    case 2: {
        ShopParams r = shop->params;
        int cur = r.selling;
        int k = MenuInput_SelectUpDownWrap((Selection *)&cur, 2, 0);
        if (k == 1) {
            Shop_SelectPrev(shop);
            r.selling = cur;
            Layout_PlayMotion(&shop->layout, 5, 1, 0);
        } else if (k == 2) {
            Shop_SelectNext(shop);
            r.selling = cur;
            Layout_PlayMotion(&shop->layout, 4, 1, 0);
        }
        Pos2 p(0.0f, cur * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&p);
        bool ok = false, back = false;
        if (MenuInput_IsCirclePressed(3)) {
            ok = true;
        } else if (MenuInput_IsCrossPressed(1)) {
            back = true;
            r.f5B = 1;
        }
        Shop_SetParam(&shop->state, &r);
        bool voice = false;
        if (back == true) {
            Leave(shop);
            FadeRect_FadeOut(&shop->fade);
            voice = true;
        } else if (ok == true) {
            switch (r.selling) {
            case 0:
                Leave(shop);
                break;
            case 1:
                Leave(shop);
                break;
            default:
                Leave(shop);
                FadeRect_FadeOut(&shop->fade);
                voice = true;
                break;
            }
        }
        if (voice)
            Shop_PlayCategoryVoice(shop);
        break;
    }
    case 3:
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 4);
        break;
    case 4: {
        ShopParams r = shop->params;
        if (r.f5B == 1) {
            r.f59 = 1;
            r.f5B = 0;
        } else {
            switch (r.selling) {
            case 0:
            case 1:
                Shop_SetState(&shop->state, Shop_UpdateCategoryMenu_method, 0);
                break;
            default:
                r.f59 = 1;
                break;
            }
        }
        Shop_SetParam(&shop->state, &r);
        break;
    }
    }
}

inline void Leave(Shop *shop, int m)
{
    Shop_SetPhase(&shop->state, 3);
    Layout_PlayMotion(&shop->layout, m, 1, 0);
    ShopPanel_SelectNext(shop);
}

void Shop_UpdateCategoryMenu(Shop *shop)
{
    switch (shop->state.phase) {
    case 0:
        ShopParams r = shop->params;
        Layout_SetPartNamed(&shop->layout, g_ShopShopCgr02Part, 0x1300030);
        Layout_SetPartNamed(&shop->layout, g_ShopShopTtl00Part, r.selling == 0 ? 0x130002D : 0x130002E);
        Layout_ClearFlags(&shop->layout, g_LayoutHidden);
        Layout_SetFlags(&shop->listLayout, g_LayoutHidden);
        int m = 1;
        if (Shop_IsPrevState(&shop->state, Shop_UpdateItemList_method) ||
            Shop_IsPrevState(&shop->state, Shop_UpdateEquipList_method))
            m = 2;
        Layout_ResetParts(&shop->layout);
        Layout_PlayMotion(&shop->layout, m, 1, 0);
        Pos2 p(0.0f, r.menuRow * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&p);
        shop->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&p);
        Shop_SetPhase(&shop->state, 1);
        break;
    case 1: {
        int m = Layout_GetFrame(&shop->layout);
        int st = shop->layout.motion;
        if (m == 11 && st == 2)
            ShopPanel_SelectNext(shop);
    }
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 2);
        break;
    case 2: {
        ShopParams r = shop->params;
        int cur = r.menuRow;
        int k = MenuInput_SelectUpDownWrap((Selection *)&cur, 2, 0);
        if (k == 1) {
            ShopPanel_SelectPrev(shop);
            r.menuRow = cur;
            Layout_PlayMotion(&shop->layout, 7, 1, 0);
        } else if (k == 2) {
            ShopPanel_SelectNext(shop);
            r.menuRow = cur;
            Layout_PlayMotion(&shop->layout, 6, 1, 0);
        }
        Pos2 p(0.0f, cur * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&p);
        bool ok = false, back = false;
        if (MenuInput_IsCirclePressed(3)) {
            ok = true;
        } else if (MenuInput_IsCrossPressed(1)) {
            back = true;
            r.f5C.v = 1;
        }
        Shop_SetParam(&shop->state, &r);
        if (back == true) {
            Leave(shop, 10);
        } else if (ok == true) {
            switch (r.menuRow) {
            case 0:
                Leave(shop, 9);
                break;
            default:
                Leave(shop, 10);
                break;
            case 1:
                Leave(shop, 9);
                break;
            }
        }
        break;
    }
    case 3:
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 4);
        break;
    case 4: {
        ShopParams r = shop->params;
        if (r.f5C.v == 1) {
            r.menuRow = 0;
            r.f5C.v = 0;
            Shop_SetState(&shop->state, Shop_UpdateTopMenu_method, 0);
        } else {
            switch (r.menuRow) {
            case 0:
                Shop_SetState(&shop->state, Shop_UpdateItemList_method, 0);
                break;
            case 1:
                Shop_SetState(&shop->state, Shop_UpdateEquipList_method, 0);
                break;
            default:
                r.menuRow = 0;
                Shop_SetState(&shop->state, Shop_UpdateTopMenu_method, 0);
                break;
            }
        }
        r.scroll = 0;
        r.row = 0;
        Shop_SetParam(&shop->state, &r);
        break;
    }
    }
}

void Shop_PlayFirstVoice(Shop *menu)
{
    int voice = -1;
    switch (menu->shopkeeper) {
    case 1:
        if (!Flag_Get(FLAG_SHOPKEEPER1_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER1_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A51 : 0x2A49;
        }
        break;
    case 2:
        if (!Flag_Get(FLAG_SHOPKEEPER2_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER2_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A52 : 0x2A4A;
        }
        break;
    case 3:
        if (!Flag_Get(FLAG_SHOPKEEPER3_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER3_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A53 : 0x2A4B;
        }
        break;
    case 4:
        if (!Flag_Get(FLAG_SHOPKEEPER4_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER4_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A54 : 0x2A4C;
        }
        break;
    case 5:
        if (!Flag_Get(FLAG_SHOPKEEPER5_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER5_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A55 : 0x2A4D;
        }
        break;
    case 6:
        if (!Flag_Get(FLAG_SHOPKEEPER6_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER6_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A56 : (g_Save.playerId == 0 ? 0x2A4E : 0x2A4F);
        }
        break;
    case 7:
        if (!Flag_Get(0x58B))
            return;
        if (!Flag_Get(FLAG_SHOPKEEPER7_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER7_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A57 : 0x2A50;
        }
        break;
    }
    if (voice < 0) {
        voice = 0x2A58;
        Flag_Set(FLAG_SHOPKEEPER1_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER2_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER3_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER4_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER5_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER6_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER7_GREETED, 0);
    }
    int delay = 0;
    Sound_PlayVoice(g_Sound, (int)((char *)voice), 1, delay, 0, 127);
}

struct __attribute__((aligned(16))) V3 {
    float x, y, z;

    V3()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

inline void Col(Surface *surface, int c)
{
    surface->color = c;
}

inline void SetPos(Surface *surface, const Pos2W &v)
{
    surface->pos = v;
}

inline void Off(Surface *surface)
{
    surface->flags &= ~g_SurfaceHidden;
}

inline Pos2W DrawItemListDigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline void Rgb2(LayoutColor &c, int r, int g, int b)
{
    c.rgba[0] = r;
    c.rgba[1] = g;
    c.rgba[2] = b;
}

inline void Rgbu(LayoutColor &c, unsigned int v)
{
    Rgb2(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF);
}

void Shop_DrawItemList(Shop *shop)
{
    if (!Shop_IsState(&shop->state, Shop_UpdateItemList_method))
        return;
    if (!shop->itemListReady)
        return;
    Pos2W cur(0.0f, 0.0f);
    Layout_GetPartPos(&shop->listLayout, Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListSharPpt03Part),
        (Vec2 *)&cur);
    Pos2W ic(0.0f, 0.0f);
    Layout_GetPartPos(&shop->listLayout,
        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListItemIcon03Part), (Vec2 *)&ic);
    ShopParams *shopParams = &shop->params;
    if (shopParams->selling == 0) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListSharNo0108Part), (Vec2 *)&num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListSharNo0108Part);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListSharCsr03Part2), (Vec2 *)&fr);
        V3 z;
        Layout_GetPartOffset3Named(&shop->listLayout, g_ShopItemListSharCsr03Part2, (Vec3W *)&z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Shop_CountOwnedItems(shop);
        if (8 <= n)
            n = 7;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(&shop->listLayout,
                Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListFont06Part), (Vec2 *)&e);
            LayoutColor ec = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part);
            Layout_DrawText(&shop->listLayout, (const Vec2 *)&e, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                "-NO DATA-", ec.word, 16, 3);
        } else {
            ShopParams *r = shopParams;
            for (int i = 0; i < n; i++) {
                ItemParam *it = (ItemParam *)Shop_GetItemAt(shop, r->scroll + i);
                if (it) {
                    Pos2W x_to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(&shop->listLayout,
                        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListFont06Part), (Vec2 *)&tp);
                    LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part);
                    LayoutColor c2 = cn;
                    if (!Shop_CanBuyItem(it, r->quantity, 0) || Shop_IsItemEntryKind2(shop, it) == 1) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == r->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    SetPos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], Item_GetIconImage(it->category, it->id));
                    SetPos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    SetPos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    x_to = Add(tp, step);
                    Layout_DrawText(&shop->listLayout, (const Vec2 *)&x_to, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                        it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DrawItemListDigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->price, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    } else if (shopParams->selling == 1) {
        int n = Item_CountOwned();
        if (n >= 8)
            n = 7;
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListSharNo0108Part2), (Vec2 *)&num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListSharNo0108Part2);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListSharCsr03Part3), (Vec2 *)&fr);
        V3 z;
        Layout_GetPartOffset3Named(&shop->listLayout, g_ShopItemListSharCsr03Part3, (Vec3W *)&z);
        fr.x -= z.x;
        fr.y -= z.y;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(&shop->listLayout,
                Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListFont06Part2), (Vec2 *)&e);
            LayoutColor ec = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part2);
            Layout_DrawText(&shop->listLayout, (const Vec2 *)&e, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                "-NO DATA-", ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                ItemParam *it = 0;
                int qty = 0;
                if (Item_GetOwned(shopParams->scroll + i, &it, &qty)) {
                    Pos2W x_to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(&shop->listLayout,
                        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopItemListFont06Part2), (Vec2 *)&tp);
                    LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part2);
                    LayoutColor c2 = cn;
                    if (!Shop_CanSellItem(it)) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == shopParams->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    SetPos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], Item_GetIconImage(it->category, it->id));
                    SetPos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    SetPos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    x_to = Add(tp, step);
                    Layout_DrawText(&shop->listLayout, (const Vec2 *)&x_to, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                        it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DrawItemListDigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->sellPrice, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    }
}

struct DrawEquipListItem {
    int a, b;
    char name[0x48];
    int buyPrice, sellPrice, f58, f5C, f60;
};

inline Pos2W DrawEquipListDigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline void Sub(Pos2W &d, float x, float y)
{
    d.x -= x;
    d.y -= y;
}

inline void Sub(Pos2W &d, const Pos2W &o)
{
    d.x -= o.x;
    d.y -= o.y;
}

void Shop_DrawEquipList(Shop *shop)
{
    if (!Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
        return;
    if (!shop->equipListReady)
        return;
    Pos2W cur(0.0f, 0.0f);
    Layout_GetPartPos(&shop->listLayout,
        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharPpt03Part), (Vec2 *)&cur);
    Pos2W ic(0.0f, 0.0f);
    Layout_GetPartPos(&shop->listLayout,
        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListItemIcon03Part), (Vec2 *)&ic);
    ShopParams *shopParams = &shop->params;
    if (shopParams->selling == 0) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharNo0108Part), (Vec2 *)&num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListSharNo0108Part);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharCsr03Part), (Vec2 *)&fr);
        V3 z;
        Layout_GetPartOffset3Named(&shop->listLayout, g_ShopEquipListSharCsr03Part, (Vec3W *)&z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Shop_CountOwnedEquips(shop);
        if (n >= 8)
            n = 7;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(&shop->listLayout,
                Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListFont06Part), (Vec2 *)&e);
            LayoutColor ec = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part);
            Layout_DrawText(&shop->listLayout, (const Vec2 *)&e, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                "-NO DATA-", ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                DrawEquipListItem *it = (DrawEquipListItem *)Shop_GetEquipAt(shop, shopParams->scroll + i);
                if (it) {
                    Pos2W to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(&shop->listLayout,
                        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListFont06Part), (Vec2 *)&tp);
                    LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part);
                    LayoutColor c2 = cn;
                    if (!Shop_CanBuyEquip((EquipParam *)it, shopParams->quantity, 0)) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == shopParams->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    SetPos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], 0x1340005);
                    SetPos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    SetPos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    to = Add(tp, step);
                    Layout_DrawText(&shop->listLayout, (const Vec2 *)&to, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                        it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DrawEquipListDigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->buyPrice, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    } else if (shopParams->selling == 1) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharNo0108Part2), (Vec2 *)&num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListSharNo0108Part2);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharCsr03Part2), (Vec2 *)&fr);
        V3 z;
        Layout_GetPartOffset3Named(&shop->listLayout, g_ShopEquipListSharCsr03Part2, (Vec3W *)&z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Equip_CountOwnedAll();
        if (n >= 8)
            n = 7;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(&shop->listLayout,
                Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListFont06Part2), (Vec2 *)&e);
            LayoutColor ec = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part2);
            Layout_DrawText(&shop->listLayout, (const Vec2 *)&e, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                "-NO DATA-", ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                DrawEquipListItem *it = 0;
                int qty = 0;
                if (Equip_GetOwned(shopParams->scroll + i, (const EquipParam **)&it, (int)&qty)) {
                    Pos2W to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(&shop->listLayout,
                        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListFont06Part2), (Vec2 *)&tp);
                    LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part2);
                    LayoutColor c2 = cn;
                    if (!Shop_CanSellEquip((int *)it)) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == shopParams->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    SetPos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], 0x1340005);
                    SetPos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    SetPos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    to = Add(tp, step);
                    Layout_DrawText(&shop->listLayout, (const Vec2 *)&to, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                        it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DrawEquipListDigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->sellPrice, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    }
}

void Shop_StaticInit(void)
{
    *((int *)(((signed char *)(&g_ShopFiles)) + 0x10)) =
        (*((int *)(((signed char *)(&g_ShopFiles)) + 0xC)) =
                (*((int *)(((signed char *)(&g_ShopFiles)) + 8)) =
                        (*((int *)(((signed char *)(&g_ShopFiles)) + 4)) =
                                (*((int *)(((signed char *)(&g_ShopFiles)) + 0)) = 0))));
    __record_needed_destruction(&g_ShopGlobalDtorNode, (int *)&g_ShopFiles);
}

int Shop_CanBuyItem(ItemParam *item, int count, int *remaining)
{
    if (item && !Shop_IsSoldOut(item->category, item->id) && Inventory_GetFreeSpace(item->category, item->id) > 0) {
        int price = item->price * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}

int Shop_CanBuyEquip(EquipParam *item, int count, int *remaining)
{
    if (item && Inventory_GetFreeSpace(item->category, item->id) > 0 && !Shop_IsSoldOut(item->category, item->id)) {
        int price = item->price * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}

int Shop_IsSoldOut(int arg0, int arg1)
{
    int r0 = Shop_GetSoldOutFlag(arg0, arg1);
    if (r0 < 0) {
        return 0;
    }
    int r1 = Flag_Get(r0);
    if (r1 == 0) {
        return 0;
    }
    return 1;
}

struct GetSoldOutFlagE {
    int val;
    int key;
};

extern "C" {
extern struct GetSoldOutFlagE g_SoldOutFlags[1];
}

int Shop_GetSoldOutFlag(int a, int b)
{
    int k = (a << 16) | b;
    for (unsigned i = 0; i < 22; i++)
        if (k == g_SoldOutFlags[i].key)
            return g_SoldOutFlags[i].val;
    return -1;
}

void Shop_SetSoldOut(int arg0, int arg1)
{
    int result = Shop_GetSoldOutFlag(arg0, arg1);
    if (result < 0) {
        return;
    }
    Flag_Set(result, 1);
}

int Shop_IsStockFull(int arg0, int arg1)
{
    int result = Inventory_GetFreeSpace(arg0, arg1);
    if (result > 0) {
        return 0;
    }
    return 1;
}

int Shop_CanSellItem(ItemParam *item)
{
    if (item == 0) {
        return 0;
    }
    return (0 < item->sellPrice);
}

unsigned char Shop_CanSellEquip(int *param_1)
{
    int iVar1;
    unsigned int local_10;
    int local_c;
    if (param_1 == (int *)0x0) {
        return 0;
    }
    iVar1 = Equip_IsEquipped((EquipEntry *)param_1);
    if (iVar1 == 1) {
        local_10 = 0;
        local_c = 0;
        Equip_FindOwned(*param_1, param_1[1], (const EquipParam **)&local_10, &local_c);
        return local_c > 1;
    }
    return 0 < param_1[0x15];
}

static inline void UpdateTabAndHelpIconsBindPart(Shop *shop, const int *ids, int slot, int index)
{
    int id = ids[index];
    int a = Layout_FindPart(&shop->layout, (const char *)ids[slot]);
    int b = Layout_FindPart(&shop->layout, (const char *)id);
    Layout_BindSwapX(&shop->layout, a, b);
}

void Shop_UpdateTabAndHelpIcons(Shop *shop)
{
    int icon = -1;
    int frame = -1;
    int isNew = 0;
    switch ((*(int *)&shop->fade.bottom)) {
    case 1:
        icon = 0x19009C;
        frame = 0x1900A8;
        isNew = shop->fade.frame;
        break;
    case 2:
        icon = 0x19009D;
        frame = 0x1900A9;
        isNew = shop->dialog.text.flags;
        break;
    }
    int part = Mob_FindPart(((Mob *)shop->mob)->layout, "tab");
    if (part != -1)
        Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, icon);
    part = Mob_FindPart(((Mob *)shop->mob)->layout, "tab02");
    if (part != -1)
        Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, frame);
    part = Mob_FindPart(((Mob *)shop->mob)->layout, "help_icon");
    if (part != -1) {
        if (isNew)
            Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, 0x1340011);
        else
            Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, -1);
    }
}

void ShopGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void ShopState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void Shop_CallState(const void *f, Menu *menu)
{
    if (*((const Fn *)f))
        (((O *)menu)->**((const Fn *)f))();
}

void Shop_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void Shop_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Shop_SetStateRef(state, &copy, force);
}

void Shop_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

struct T {
    int w[24];
};

struct O {
    char p[0x14];
    T cur;
};

inline bool Same(const T *a, const T *b)
{
    return a == b;
}

inline bool Diff(const T *a, const T *b)
{
    return !Same(a, b);
}

void Shop_SetParam(void *o, const ShopParams *shopParams)
{
    T *c = &((O *)o)->cur;
    if (Diff((const T *)shopParams, c))
        *c = *((const T *)shopParams);
}

bool Shop_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool Shop_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Shop_StateRefEquals(state, &copy);
}

bool Shop_PrevStateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->previous == *method;
}

bool Shop_IsPrevState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Shop_PrevStateRefEquals(state, &copy);
}
