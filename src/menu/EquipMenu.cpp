#include "game/file_ref.h"
#include "game/list_cursor.h"
#include "game/array_funcs.h"
#include "game/equip_menu.h"
#include "game/chunk_funcs.h"
#include "game/command_funcs.h"
#include "game/equip_funcs.h"
#include "game/equip_globals.h"
#include "game/equip_menu_funcs.h"
#include "game/equip_menu_globals.h"
#include "game/equip_menu_state_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/libc_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/number_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/part_id.h"
#include "game/popup_dialog_funcs.h"
#include "game/screen_state.h"
#include "game/scroll_bar_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern StateOf<EquipMenuParams> *EquipMenuState_Ctor(StateOf<EquipMenuParams> *s);
extern int g_EquipMenuEqpHelp02Part;
extern const char *g_EquipFontParts[13];
extern const PartId D_089B51E4[13];
extern int g_EquipMenuPartsReady;
extern const char *g_EquipMenuFont04Part;
extern const char *g_EquipMenuFont05Part;
extern const char *g_EquipMenuMpNoPart;
extern char g_EquipDetailMpText[64];
extern ScreenStateFunc D_089B50FC;
extern const ScreenStateFunc EquipMenu_UpdateMain_method, EquipMenu_LoadPack_method, Equip_LoadAssets_method,
    EquipMenu_Finish_method, Equip_Unload_method;
extern char s_pack_equip[1];
extern const char s_fmt_02d[1];
}

bool EquipMenu_Open(int a, int b)
{
    if (!g_EquipMenu) {
        struct EquipMenu *equipMenu = 0;
        struct EquipMenu *p = (struct EquipMenu *)Mem_New(2832);
        if (p) {
            EquipMenu_Ctor(p, a, b);
            equipMenu = p;
        }
        g_EquipMenu = equipMenu;
    }
    return g_EquipMenu != 0;
}

void EquipMenu_Close(void)
{
    if (g_EquipMenu) {
        g_EquipMenu->done = 1;
        g_EquipMenu = 0;
    }
}

int EquipMenu_IsDone(void)
{
    if (g_EquipMenu != 0) {
        return 0;
    }
    return 1;
}

unsigned char EquipMenu_IsReady(void)
{
    EquipMenu *equipMenu = g_EquipMenu;
    if (!equipMenu)
        return 0;
    EquipMenuParams *params = &equipMenu->params;
    int r = 0;
    if (EquipMenu_IsState((ScreenState *)((int *)&equipMenu->state), EquipMenu_UpdateMain_method) != 0 &&
        params->started == 0)
        r = 1;
    return r;
}

int EquipMenu_Ctor(EquipMenu *equipMenu, unsigned int param_2, unsigned int param_3)
{
    int param_1 = (int)equipMenu;
    int iVar1;

    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&EquipMenu_vtable;
    Layout_Init((Layout *)(param_1 + 0x50));
    __vec_new((void *)(param_1 + 0xb0), 5, 0x50, Surface_Ctor);
    __vec_new((void *)(param_1 + 0x240), 2, 0x50, Surface_Ctor);
    __vec_new((void *)(param_1 + 0x2e0), 2, 0x50, Surface_Ctor);
    __vec_new((void *)(param_1 + 0x380), 2, 0x50, Surface_Ctor);
    __vec_new((void *)(param_1 + 0x420), 6, 0x50, Surface_Ctor);
    __vec_new((void *)(param_1 + 0x600), 6, 0x50, Surface_Ctor);
    __vec_new((void *)(param_1 + 0x7e0), 2, 0x50, Surface_Ctor);
    Layout_Ctor((Layout *)(param_1 + 0x880));
    ListCursor_Ctor((void *)(param_1 + 0x8e0));
    EquipMenuState_Ctor((StateOf<EquipMenuParams> *)(param_1 + 0x8ec));
    FileBuf_Ctor((FileRef *)(param_1 + 0x91c));
    ScrollBar_Ctor((ScrollBar *)(param_1 + 0x930));
    iVar1 = param_1 + 0x9c0;
    PopupDialog_Ctor((PopupDialog *)iVar1);
    *(unsigned int *)(param_1 + 0xaf0) = 0;
    *(unsigned int *)(param_1 + 0xaf4) = param_2;
    *(unsigned int *)(param_1 + 0xaf8) = param_3;
    *(unsigned int *)(param_1 + 0xafc) = 4;
    *(unsigned char *)(param_1 + 0xb00) = 0;
    *(unsigned int *)(param_1 + 0xb04) = 0;
    Task_AddChild(g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 7);
    PopupDialog_SetNoPause((PopupDialog *)iVar1, 1);
    PopupDialog_SetMode((PopupDialog *)iVar1, 1);
    PopupDialog_SetLayer((PopupDialog *)iVar1, 1);
    Task_SetState((ScreenState *)(param_1 + 0x8ec), EquipMenu_LoadPack_method, 0);
    return param_1;
}

void EquipMenu_Dtor(EquipMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)EquipMenu_vtable;
        PopupDialog_Dtor(&menu->dialog, 2);
        ScrollBar_Dtor((ScrollBar *)&menu->scrollBar, 2);
        FileBuf_Dtor((int)((char *)&menu->text), 2);
        EquipMenuState_Dtor(((char *)&menu->state), 2);
        ListCursor_Dtor(((char *)&menu->cursor), 2);
        Layout_Dtor(&menu->indicator, 2);
        __vec_delete(((char *)&menu->skillIcons), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->listEquippedMarks), 6, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->listIcons), 6, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->effectIcons), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->slotEquippedMarks), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->slotIcons), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->countMarks), 5, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (f & 1)
            Mem_Free(menu);
    }
}

void EquipMenu_LoadPack(EquipMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_equip, 0, -1, 0, 0);
        Task_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Task_SetState(&menu->state, Equip_LoadAssets_method, false);
        break;
    }
}

void EquipMenu_ReleasePack(EquipMenu *menu)
{
    Task_SetState(&menu->state, EquipMenu_Finish_method, 0);
}

void EquipMenu_Finish(EquipMenu *menu)
{
    menu->finished = 1;
}

struct __attribute__((aligned(16))) DigitSize {
    float width;
    float height;

    DigitSize(float w, float h) : width(w), height(h) {}
};

// namespace

void EquipMenu_DrawNumber(void *, const Vec2 *position, int number, int layer)
{
    if (number >= 0) {
        static DigitSize size(12.0f, 16.0f);
        Number_DrawEx((int *)g_EquipDigitImages, (Vec2A *)&size, (Vec2A *)position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}

typedef struct V2 V2;

typedef struct V V;

struct V2 {
    char pad[0x34];
    int f;
    char p[0x50 - 0x38];
};

struct V {
    char pad[0xB0];
    struct V2 e[5];
};

void EquipMenu_HideIcons(void *sArg)
{
    V *s = (V *)sArg;
    for (int i = 0; i < 5; i++) {
        (*(s->e - (-i))).f |= g_SurfaceHidden;
    }
}

int EquipMenu_IsFirstListSelected(EquipMenu *menu)
{
    if (menu->state.phase < 0) {
        return 0;
    }
    if ((menu->state.phase < 9) == 0) {
        return 0;
    }
    return 1;
}

int EquipMenu_IsSecondListSelected(EquipMenu *menu)
{
    if ((menu->state.phase < 9) != 0) {
        return 0;
    }
    if ((menu->state.phase < 14) == 0) {
        return 0;
    }
    return 1;
}

void EquipMenu_UpdateTab(EquipMenu *menu)
{
    if (menu->helpTab == 0)
        Layout_SetPartNamed(&menu->layout, (const char *)g_EquipMenuEqpHelp02Part, 0x1320008);
    else if (menu->helpTab == 1)
        Layout_SetPartNamed(&menu->layout, (const char *)g_EquipMenuEqpHelp02Part, 0x1320009);
}

inline unsigned int Rgba(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

inline void SetPos(Surface *surface, const Pos2 &p)
{
    (*(Pos2 *)&surface->pos) = p;
}

inline void SetF28(Surface *surface, int a)
{
    surface->priority = a;
}

inline void On(Surface *surface)
{
    surface->enabled = 1;
}

inline void Or(Surface *surface, unsigned int m)
{
    surface->flags |= m;
}

inline void Alpha(Surface *surface, int a)
{
    surface->color = (a << 24) | (((surface->color >> 16) & 0xFF) << 16) | (((surface->color >> 8) & 0xFF) << 8) |
                     (surface->color & 0xFF);
}

void EquipMenu_UpdateMain(EquipMenu *menu)
{
    switch (menu->state.phase) {
    case 0: {
        EquipMenuParams p = menu->params;
        p.startScroll = menu->savedScroll;
        p.startRow = menu->savedRow;
        if (!p.initialized.v) {
            Layout_Setup(&menu->layout, 0x413, 0x413, 0x132, 1, 1);
            Layout_SetFlags(&menu->layout, (unsigned int)D_08A29364);
            Pos2 v(0.0f, -2.0f);
            Layout_SetPartOffset(&menu->layout, 0x2A, (const Vec2 *)&v);
            for (unsigned int i = 0; i < 13; i++)
                Layout_SetPartNamed(&menu->layout, D_089B51E4[i].name, D_089B51E4[i].id);
            if (g_EquipMenuPartsReady == 0) {
                g_EquipMenuPartsReady = 1;
                g_EquipFontParts[12] = g_EquipMenuEqpColonPart;
            }
            for (unsigned int i = 0; i < 13; i++)
                Layout_ShowPartImageNamed(&menu->layout, g_EquipFontParts[i], 0);
            MenuIndicator_Init((Layout *)&menu->indicator);
            for (int i = 0; i < 5; i++) {
                Pos2 p0;
                p0.y = p0.x = 0.0f;
                (*(Pos2 *)&menu->countMarks[i].pos) = p0;
                SetF28(&menu->countMarks[i], 14);
                Or(&menu->countMarks[i], g_SurfaceHidden);
                Surface_SetResource((Surface *)&menu->countMarks[i], 0x1340044);
                On(&menu->countMarks[i]);
            }
            for (int i = 0; i < 2; i++) {
                Pos2 p1;
                p1.y = p1.x = 0.0f;
                (*(Pos2 *)&menu->slotIcons[i].pos) = p1;
                SetF28(&menu->slotIcons[i], 14);
                Surface_SetResource((Surface *)&menu->slotIcons[i], 0x1340005);
                On(&menu->slotIcons[i]);
                (*(Pos2 *)&menu->slotEquippedMarks[i].pos) = p1;
                SetF28(&menu->slotEquippedMarks[i], 15);
                Surface_SetResource((Surface *)&menu->slotEquippedMarks[i], 0x1340004);
                On(&menu->slotEquippedMarks[i]);
            }
            for (int i = 0; i < 2; i++) {
                Surface &f = menu->effectIcons[i];
                Pos2 p2;
                p2.y = p2.x = 0.0f;
                (*(Pos2 *)&f.pos) = p2;
                SetF28(&f, 14);
                Surface_SetResource((Surface *)&menu->effectIcons[i], 0x1340000);
                On(&menu->effectIcons[i]);
            }
            for (int i = 0; i < 2; i++) {
                Pos2 p3;
                p3.y = p3.x = 0.0f;
                (*(Pos2 *)&menu->skillIcons[i].pos) = p3;
                SetF28(&menu->skillIcons[i], 14);
                Alpha(&menu->skillIcons[i], 0);
                Surface_SetResource((Surface *)&menu->skillIcons[i], 0x134000E);
                On(&menu->skillIcons[i]);
            }
            for (int i = 0; i < 6; i++) {
                Pos2 p4;
                p4.y = p4.x = 0.0f;
                (*(Pos2 *)&menu->listIcons[i].pos) = p4;
                SetF28(&menu->listIcons[i], 14);
                Or(&menu->listIcons[i], g_SurfaceHidden);
                Surface_SetResource((Surface *)&menu->listIcons[i], 0x1340005);
                On(&menu->listIcons[i]);
                (*(Pos2 *)&menu->listEquippedMarks[i].pos) = p4;
                SetF28(&menu->listEquippedMarks[i], 14);
                Or(&menu->listEquippedMarks[i], g_SurfaceHidden);
                Surface_SetResource((Surface *)&menu->listEquippedMarks[i], 0x1340004);
                On(&menu->listEquippedMarks[i]);
            }
            ScrollBar_SetAdditive(&menu->scrollBar);
            EquipMenu_UpdateTab((EquipMenu *)menu);
        }
        Layout_PlayMotion(&menu->layout, 0, 1, 0);
        p.initialized.v = true;
        EquipMenu_SetParam((ScreenState *)(ScreenState *)&menu->state, (const EquipMenuParams *)&p);
        Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 2);
        break;
    case 2:
        if (MenuInput_IsCirclePressed(3)) {
            EquipMenuParams p = menu->params;
            p.scroll = 0;
            p.row = 0;
            EquipMenu_SetParam((ScreenState *)(ScreenState *)&menu->state, (const EquipMenuParams *)&p);
            ListCursor_Reset(&menu->cursor);
            Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 5);
        } else if (MenuInput_IsTrianglePressed(0)) {
            int se = 7;
            const EquipMenuParams *args = &menu->params;
            if (args->slot == 0 && Equip_GetSlot0()) {
                Equip_ClearSlot0();
                se = 5;
            } else if (args->slot == 1 && Equip_GetSlot1()) {
                Equip_ClearSlot1();
                se = 5;
            }
            Se_Play(se);
        } else if (MenuInput_IsSquarePressed(0)) {
            menu->helpTab = menu->helpTab == 0;
            EquipMenu_UpdateTab((EquipMenu *)menu);
            Se_Play(31);
        } else if (MenuInput_IsCrossPressed(0) == 1) {
            Se_Play(SE_CANCEL);
            Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 3);
        } else {
            EquipMenuParams p = menu->params;
            int tab = p.slot;
            if (MenuInput_SelectUpDown(&tab, 1, 0, 1) && tab != p.slot) {
                p.slot = tab;
                if (p.slot == 0)
                    Layout_PlayMotion(&menu->layout, 4, 1, 0);
                else
                    Layout_PlayMotion(&menu->layout, 3, 1, 0);
            }
            EquipMenu_SetParam((ScreenState *)(ScreenState *)&menu->state, (const EquipMenuParams *)&p);
        }
        break;
    case 3:
        EquipMenu_BindMotionParts((char *)menu);
        Layout_PlayMotion(&menu->layout, 6, 1, 0);
        Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 4);
        break;
    case 4:
        if (Layout_IsMotionStop(&menu->layout))
            Task_SetState((ScreenState *)(ScreenState *)&menu->state, Equip_Unload_method, 0);
        break;
    case 5:
        EquipMenu_BindMotionParts((char *)menu);
        Layout_PlayMotion(&menu->layout, 5, 1, 0);
        Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 6);
        break;
    case 6:
        if (Layout_IsMotionStop(&menu->layout))
            Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 9);
        break;
    case 7:
        EquipMenu_BindMotionParts((char *)menu);
        Layout_PlayMotion(&menu->layout, 5, 1, 1);
        Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 8);
        break;
    case 8:
        Layout_GetFrame(&menu->layout);
        if (Layout_IsMotionStopAt(&menu->layout, 5) == 1) {
            Layout_ResetParts(&menu->layout);
            EquipMenuParams p = menu->params;
            if (p.slot == 0)
                Layout_PlayMotion(&menu->layout, 4, 1, 0);
            else
                Layout_PlayMotion(&menu->layout, 3, 1, 0);
            Layout_SkipToEnd(&menu->layout);
            Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 2);
        }
        break;
    case 9: {
        EquipMenu_BindMotionParts((char *)menu);
        Layout_PlayMotion(&menu->layout, 1, 1, 0);
        Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 10);
        EquipMenu_HideIcons(menu);
        float n = Equip_CountOwnedValid();
        ScrollBar_SetupEx(&menu->scrollBar, 105.0f, n * 23.0f, 0xFFBA8914, n, 0xFF252117, 1, 14);
        break;
    }
    case 10:
        if (Layout_IsMotionStop(&menu->layout))
            Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 11);
        break;
    case 11:
        if (!PopupDialog_IsOpen((PopupDialog *)&menu->dialog)) {
            if (MenuInput_IsCirclePressed(-1) == 1) {
                const EquipMenuParams *args = &menu->params;
                EquipEntry items[5];
                int n = Equip_ListOwned(items, 5, args->scroll);
                int se = 7;
                if (n > 0 && args->row < n) {
                    EquipEntry *it = &items[args->row];
                    if (!Equip_IsEquipped(it)) {
                        if (args->slot == 0) {
                            if (Equip_IsSlot0Locked()) {
                                void *c = (void *)Chunk_Find((FileRef *)&menu->text, 10);
                                if (c)
                                    PopupDialog_SetText((PopupDialog *)&menu->dialog, (const char *)c, 0);
                            } else if (Equip_TrySetSlot0((EquipParam *)it)) {
                                se = 24;
                                Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 12);
                            }
                        } else if (args->slot == 1) {
                            if (Equip_IsSlot1Locked()) {
                                void *c = (void *)Chunk_Find((FileRef *)&menu->text, 11);
                                if (c)
                                    PopupDialog_SetText((PopupDialog *)&menu->dialog, (const char *)c, 0);
                            } else if (Equip_TrySetSlot1((EquipParam *)it)) {
                                se = 24;
                                Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 12);
                            }
                        }
                    }
                }
                Se_Play(se);
            } else if (MenuInput_IsTrianglePressed(0)) {
                int se = 7;
                const EquipMenuParams *args = &menu->params;
                EquipEntry items[5];
                int n = Equip_ListOwned(items, 5, args->scroll);
                if (n > 0 && args->row < n) {
                    EquipEntry *it = &items[args->row];
                    int e0 = Equip_GetSlot0();
                    int e1 = Equip_GetSlot1();
                    if (Equip_IsSame((EquipParam *)it, (int *)e0)) {
                        Equip_ClearSlot0();
                        se = 5;
                    } else if (Equip_IsSame((EquipParam *)it, (int *)e1)) {
                        Equip_ClearSlot1();
                        se = 5;
                    }
                }
                Se_Play(se);
            } else if (MenuInput_IsSquarePressed(0)) {
                menu->helpTab = menu->helpTab == 0;
                EquipMenu_UpdateTab((EquipMenu *)menu);
                Se_Play(31);
            } else if (MenuInput_IsCrossPressed(1) == 1) {
                Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 12);
            }
            {
                EquipMenuParams p = menu->params;
                int n = Equip_CountOwnedValid();
                int m = 5;
                if (n < 5)
                    m = n;
                if (m < 5) {
                    MenuInput_ScrollList(&p.scroll, &p.row, n, m);
                } else {
                    bool wrap = false;
                    int r = ListCursor_Update(&menu->cursor, n, m, (unsigned char *)&wrap);
                    if (r) {
                        p.scroll = menu->cursor.index - menu->cursor.row;
                        p.row = menu->cursor.row;
                        if (r == 2) {
                            if (wrap)
                                ScrollBar_ToTop(&menu->scrollBar);
                            else
                                ScrollBar_ScrollDown(&menu->scrollBar, 1);
                        } else if (r == 1) {
                            if (wrap)
                                ScrollBar_ToEnd(&menu->scrollBar);
                            else
                                ScrollBar_ScrollUp(&menu->scrollBar, 1);
                        }
                    }
                }
                EquipMenu_SetParam((ScreenState *)(ScreenState *)&menu->state, (const EquipMenuParams *)&p);
            }
        }
        break;
    case 12:
        if (--menu->repeatDelay < 0) {
            Layout_PlayMotion(&menu->layout, 7, 1, 0);
            Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 13);
            menu->repeatDelay = 4;
        }
        break;
    case 13:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            Task_SetPhase((ScreenState *)(ScreenState *)&menu->state, 7);
        break;
    }
}

struct __attribute__((aligned(16))) P2 {
    float x, y;

    void Down(float d) { y -= d; }

    P2() {}

    P2(float a, float b)
    {
        x = a;
        y = b;
    }
};

struct Texts {
    const char *a, *b, *c;

    Texts()
    {
        a = 0;
        b = 0;
        c = 0;
    }
};

inline int Id(const EquipMenuParams *equipMenuParams)
{
    const EquipMenuParams *t = equipMenuParams;
    return t->scroll;
}

inline EquipMenuParams Cp(const EquipMenuParams *equipMenuParams)
{
    return *equipMenuParams;
}

extern "C" {
void Layout_DrawTextNamed(void *, const char *, P2 *, const char *, P2 *, int, int, int, bool);
}

void EquipMenu_DrawDetail(EquipMenu *equipMenu, EquipParam *equipParam)
{
    int ok = 1;
    if (!equipParam)
        ok = 0;
    EquipEntry slots[5];
    int n = Equip_ListOwned(slots, 5, Id(&((EquipMenuParams *)&equipMenu->params)[0]));
    const char *text = (const char *)Equip_GetSkillName(equipParam);
    const char *mp = (const char *)Command_FormatBoostMp(equipParam);
    if (n <= 0 || (!text && !mp && equipMenu->helpTab == 0))
        ok = 0;
    int a = -1, b = -1;
    Equip_GetSkillIcons(equipParam, equipMenu->helpTab, (unsigned int *)&a, (unsigned int *)&b);
    Surface_SetResource(&equipMenu->skillIcons[0], a);
    Surface_SetResource(&equipMenu->skillIcons[1], b);
    if (ok) {
        for (int i = 0; i < 2; i++) {
            Surface *surface = &equipMenu->effectIcons[i];
            surface->flags &= ~g_SurfaceHidden;
        }
        int c = -1, d = -1;
        Equip_GetEffectIcons(equipParam, equipMenu->helpTab, &c, &d);
        Surface_SetResource(&equipMenu->effectIcons[0], c);
        Surface_SetResource(&equipMenu->effectIcons[1], d);
        if (equipMenu->helpTab == 0) {
            int e = -1, f = -1;
            Equip_GetEffectIcons(equipParam, equipMenu->helpTab, &e, &f);
            P2 pos(-8.0f, 0.0f);
            Texts t;
            Equip_FormatEffectText(equipParam, (char **)&t.a, &t.b, &t.c);
            Layout_DrawTextNamed(((char *)&equipMenu->layout), g_EquipMenuFont04Part, (P2 *)&g_LayoutTextScale, mp,
                &pos, 16, 3, -1, false);
            Layout_DrawTextNamed(((char *)&equipMenu->layout), g_EquipMenuFont05Part, (P2 *)&g_LayoutTextScale, t.a,
                &pos, 16, 3, -1, false);
            Surface_SetResource(&equipMenu->effectIcons[0], f);
            pos.y = 21.0f;
            Equip_GetSkillTexts(equipParam, &t.a, &t.b, &t.c);
            Layout_DrawTextNamed(((char *)&equipMenu->layout), g_EquipMenuFont04Part, (P2 *)&g_LayoutTextScale, text,
                &pos, 16, 3, -1, false);
            Layout_DrawTextNamed(((char *)&equipMenu->layout), g_EquipMenuFont05Part, (P2 *)&g_LayoutTextScale, t.a,
                &pos, 16, 3, -1, false);
            Surface_SetResource(&equipMenu->effectIcons[1], e);
        } else {
            P2 pos(-8.0f, 0.0f);
            const char *t1 = equipParam->help, *t2 = equipParam->help2;
            Layout_DrawTextNamed(((char *)&equipMenu->layout), g_EquipMenuFont04Part, (P2 *)&g_LayoutTextScale, t1,
                &pos, 16, 3, -1, false);
            pos.y += 21.0f;
            Layout_DrawTextNamed(((char *)&equipMenu->layout), g_EquipMenuFont04Part, (P2 *)&g_LayoutTextScale, t2,
                &pos, 16, 3, -1, false);
        }
        if (equipMenu->helpTab == 0 && text) {
            Layout_ShowPart(&equipMenu->layout, 0x2A, true);
            int v = Equip_GetSkillData08(equipParam);
            P2 pos(0.0f, 0.0f);
            Layout_GetPartPos(
                &equipMenu->layout, Layout_FindPart(&equipMenu->layout, g_EquipMenuMpNoPart), (Vec2 *)&pos);
            pos.x -= g_LayoutTextScale.x * 0.5f;
            pos.y += g_LayoutTextScale.y * 0.75f;
            pos.Down(2.0f);
            LayoutColor col = Layout_GetPartColorNamed(&equipMenu->layout, g_EquipMenuMpNoPart);
            memset(g_EquipDetailMpText, 0, 64);
            sprintf(g_EquipDetailMpText, s_fmt_02d, v);
            Layout_DrawText(&equipMenu->layout, (const Vec2 *)&pos, (const Vec2 *)&g_EquipDetailTextSize,
                g_EquipDetailMpText, col.word, 16, 3);
        } else
            Layout_ShowPart(&equipMenu->layout, 0x2A, false);
    } else {
        for (int i = 0; i < 2; i++) {
            Surface *surface = &equipMenu->effectIcons[i];
            surface->flags |= g_SurfaceHidden;
        }
        Layout_ShowPart(&equipMenu->layout, 0x2A, false);
    }
}

extern "C" {
StateOf<EquipMenuParams> *EquipMenuState_Ctor(StateOf<EquipMenuParams> *s)
{
    s->state.current = D_089B50FC;
    s->state.previous = D_089B50FC;
    s->state.phase = 0;
    s->params.scroll = 0;
    s->params.row = 0;
    s->params.startScroll = -1;
    s->params.startRow = -1;
    s->params.slot = 0;
    s->params.f14 = 0;
    s->params.started = 0;
    s->params.initialized = 0;
    return s;
}
}

void EquipMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void EquipMenu_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}

void EquipMenu_SetParam(ScreenState *state, const EquipMenuParams *equipMenuParams)
{
    if (*equipMenuParams != ((StateOf<EquipMenuParams> *)state)->params) {
        EquipMenuParams *params = &((StateOf<EquipMenuParams> *)state)->params;
        *params = *equipMenuParams;
    }
}

bool EquipMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool EquipMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return EquipMenu_StateRefEquals(state, &copy);
}
