#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
#include "game/equip_menu.h"
#include "game/array_funcs.h"
#include "game/asset_buffer.h"
#include "game/chunk_funcs.h"
#include "game/command_funcs.h"
#include "game/equip_funcs.h"
#include "game/equip_globals.h"
#include "game/equip_menu_funcs.h"
#include "game/equip_menu_globals.h"
#include "game/equip_menu_state_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/libc_funcs.h"
#include "game/list_cursor.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob.h"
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
extern REF(const char) g_EquipFontParts[13];
extern const PartId g_EquipMenuParts[13];
extern int g_EquipMenuPartsReady;
extern REF(const char) g_EquipMenuFont04Part;
extern REF(const char) g_EquipMenuFont05Part;
extern REF(const char) g_EquipMenuMpNoPart;
extern char g_EquipDetailMpText[64];
extern REF(const char) g_EquipMotionParts[6];
extern REF(const char) g_EquipMenuShar32x3210Part;
extern REF(const char) g_EquipMenuShar32x3203Part;
extern REF(const char) g_EquipMenuEquipIcon01Part;
extern REF(const char) g_EquipMenuEquipIcon02Part;
extern REF(const char) g_EquipMenuCodeIcon00Part;
extern REF(const char) g_EquipMenuSharX00Part;
extern char g_EquipGlobalDtorNode[UNSIZED];
extern Vec2 g_EquipDetailTextSize;
void __record_needed_destruction(void *);
extern ScreenStateFunc EquipMenu_NoState_method;
extern const ScreenStateFunc EquipMenu_UpdateMain_method, EquipMenu_LoadPack_method, Equip_LoadAssets_method,
    EquipMenu_Finish_method, Equip_Unload_method;
extern char s_pack_equip[UNSIZED];
extern const char s_fmt_02d[UNSIZED];
}

bool EquipMenu_Open(int mode, int arg)
{
    if (!g_EquipMenu) {
        struct EquipMenu *equipMenu = 0;
        struct EquipMenu *created = (struct EquipMenu *)Mem_New(2832);
        if (created) {
            EquipMenu_Ctor(created, mode, arg);
            equipMenu = created;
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

extern "C" void EquipMenu_Start(void)
{
    EquipMenu *menu = g_EquipMenu;
    if (menu) {
        EquipMenuParams params = menu->params;
        params.started = 1;
        params.scroll = 0;
        params.row = 0;
        EquipMenu_SetParam(&menu->state, &params);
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
    if (EquipMenu_IsState(&equipMenu->state, EquipMenu_UpdateMain_method) != 0 && params->started == 0)
        r = 1;
    return r;
}

Addr EquipMenu_Ctor(EquipMenu *menu, unsigned int savedScroll, unsigned int savedRow)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = EquipMenu_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->countMarks, 5, sizeof(Surface), Surface_Ctor);
    __vec_new(menu->slotIcons, 2, sizeof(Surface), Surface_Ctor);
    __vec_new(menu->slotEquippedMarks, 2, sizeof(Surface), Surface_Ctor);
    __vec_new(menu->effectIcons, 2, sizeof(Surface), Surface_Ctor);
    __vec_new(menu->listIcons, 6, sizeof(Surface), Surface_Ctor);
    __vec_new(menu->listEquippedMarks, 6, sizeof(Surface), Surface_Ctor);
    __vec_new(menu->skillIcons, 2, sizeof(Surface), Surface_Ctor);
    Layout_Ctor(&menu->indicator);
    ListCursor_Ctor(&menu->cursor);
    EquipMenuState_Ctor((StateOf<EquipMenuParams> *)&menu->state);
    FileBuf_Ctor(&menu->text);
    ScrollBar_Ctor(&menu->scrollBar);
    PopupDialog *dialog = &menu->dialog;
    PopupDialog_Ctor(dialog);
    menu->helpTab = 0;
    menu->savedScroll = savedScroll;
    menu->savedRow = savedRow;
    menu->repeatDelay = 4;
    menu->finished = 0;
    menu->fB04 = 0;
    Task_AddChild(g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    PopupDialog_SetNoPause(dialog, 1);
    PopupDialog_SetMode(dialog, 1);
    PopupDialog_SetLayer(dialog, 1);
    Task_SetState(&menu->state, EquipMenu_LoadPack_method, 0);
    return (Addr)menu;
}

void EquipMenu_Dtor(EquipMenu *menu, int flags)
{
    if (menu) {
        menu->vtable = EquipMenu_vtable;
        PopupDialog_Dtor(&menu->dialog, 2);
        ScrollBar_Dtor(&menu->scrollBar, 2);
        FileBuf_Dtor((Addr)&menu->text, 2);
        EquipMenuState_Dtor(&menu->state, 2);
        ListCursor_Dtor(&menu->cursor, 2);
        Layout_Dtor(&menu->indicator, 2);
        __vec_delete(&menu->skillIcons, 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(&menu->listEquippedMarks, 6, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(&menu->listIcons, 6, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(&menu->effectIcons, 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(&menu->slotEquippedMarks, 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(&menu->slotIcons, 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(&menu->countMarks, 5, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (flags & 1)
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

struct V2 {
    char pad[0x34];
    int f;
    char p[0x50 - 0x38];
};

void EquipMenu_HideIcons(EquipMenu *equipMenu)
{
    for (int i = 0; i < 5; i++) {
        (*(equipMenu->countMarks - (-i))).flags |= g_SurfaceHidden;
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
        Layout_SetPartNamed(&menu->layout, (const char *)AS_POINTER(g_EquipMenuEqpHelp02Part), 0x1320008);
    else if (menu->helpTab == 1)
        Layout_SetPartNamed(&menu->layout, (const char *)AS_POINTER(g_EquipMenuEqpHelp02Part), 0x1320009);
}

inline void SetPriority(Surface *surface, int priority)
{
    surface->priority = priority;
}

inline void EnableSurface(Surface *surface)
{
    surface->enabled = 1;
}

inline void AddFlags(Surface *surface, unsigned int flags)
{
    surface->flags |= flags;
}

inline void Alpha(Surface *surface, int a)
{
    surface->color = (a << 24) | (((surface->color >> 16) & 0xFF) << 16) | (((surface->color >> 8) & 0xFF) << 8) |
                     (surface->color & 0xFF);
}

static inline void MoveEquipCursor(EquipMenu *menu)
{
    EquipMenuParams params = menu->params;
    int ownedValidCount = Equip_CountOwnedValid();
    int rows = 5;
    if (ownedValidCount < 5)
        rows = ownedValidCount;
    if (rows < 5) {
        MenuInput_ScrollList(&params.scroll, &params.row, ownedValidCount, rows);
    } else {
        bool wrap = false;
        int moved = ListCursor_Update(&menu->cursor, ownedValidCount, rows, (unsigned char *)&wrap);
        if (moved) {
            params.scroll = menu->cursor.index - menu->cursor.row;
            params.row = menu->cursor.row;
            if (moved == 2) {
                if (wrap)
                    ScrollBar_ToTop(&menu->scrollBar);
                else
                    ScrollBar_ScrollDown(&menu->scrollBar, 1);
            } else if (moved == 1) {
                if (wrap)
                    ScrollBar_ToEnd(&menu->scrollBar);
                else
                    ScrollBar_ScrollUp(&menu->scrollBar, 1);
            }
        }
    }
    EquipMenu_SetParam(&menu->state, &params);
}

static inline void UnequipSelectedSlot(EquipMenu *menu)
{
    int se = 7;
    const EquipMenuParams *params = &menu->params;
    if (params->slot == 0 && Equip_GetSlot0()) {
        Equip_ClearSlot0();
        se = 5;
    } else if (params->slot == 1 && Equip_GetSlot1()) {
        Equip_ClearSlot1();
        se = 5;
    }
    Se_Play(se);
}

static inline void InitListRow(EquipMenu *menu, int i, Pos2 &pos)
{
    pos.y = pos.x = 0.0f;
    (*(Pos2 *)&menu->listIcons[i].pos) = pos;
    SetPriority(&menu->listIcons[i], 14);
    AddFlags(&menu->listIcons[i], g_SurfaceHidden);
    Surface_SetResource(&menu->listIcons[i], 0x1340005);
    EnableSurface(&menu->listIcons[i]);
    (*(Pos2 *)&menu->listEquippedMarks[i].pos) = pos;
    SetPriority(&menu->listEquippedMarks[i], 14);
    AddFlags(&menu->listEquippedMarks[i], g_SurfaceHidden);
    Surface_SetResource(&menu->listEquippedMarks[i], 0x1340004);
    EnableSurface(&menu->listEquippedMarks[i]);
}

static inline void InitEquipParts(EquipMenu *menu, Pos2 &pos)
{
    Layout_SetPartOffset(&menu->layout, 0x2A, (const Vec2 *)&pos);
    for (unsigned int i = 0; i < 13; i++)
        Layout_SetPartNamed(&menu->layout, g_EquipMenuParts[i].name, g_EquipMenuParts[i].id);
    if (g_EquipMenuPartsReady == 0) {
        g_EquipMenuPartsReady = 1;
        g_EquipFontParts[12] = g_EquipMenuEqpColonPart;
    }
    for (unsigned int i = 0; i < 13; i++)
        Layout_ShowPartImageNamed(&menu->layout, g_EquipFontParts[i], 0);
    MenuIndicator_Init(&menu->indicator);
}

static inline void InitSlotIcon(EquipMenu *menu, int i, Pos2 &pos)
{
    pos.y = pos.x = 0.0f;
    (*(Pos2 *)&menu->slotIcons[i].pos) = pos;
    SetPriority(&menu->slotIcons[i], 14);
    Surface_SetResource(&menu->slotIcons[i], 0x1340005);
    EnableSurface(&menu->slotIcons[i]);
    (*(Pos2 *)&menu->slotEquippedMarks[i].pos) = pos;
    SetPriority(&menu->slotEquippedMarks[i], 15);
    Surface_SetResource(&menu->slotEquippedMarks[i], 0x1340004);
    EnableSurface(&menu->slotEquippedMarks[i]);
}

static inline void PlaySlotMotion(EquipMenu *menu, EquipMenuParams &params)
{
    if (params.slot == 0)
        Layout_PlayMotion(&menu->layout, 4, 1, 0);
    else
        Layout_PlayMotion(&menu->layout, 3, 1, 0);
}

static inline void InitCountMark(EquipMenu *menu, int i, Pos2 &pos)
{
    pos.y = pos.x = 0.0f;
    (*(Pos2 *)&menu->countMarks[i].pos) = pos;
    SetPriority(&menu->countMarks[i], 14);
    AddFlags(&menu->countMarks[i], g_SurfaceHidden);
    Surface_SetResource(&menu->countMarks[i], 0x1340044);
    EnableSurface(&menu->countMarks[i]);
}

static inline void InitSkillIcon(EquipMenu *menu, int i, Pos2 &pos)
{
    pos.y = pos.x = 0.0f;
    (*(Pos2 *)&menu->skillIcons[i].pos) = pos;
    SetPriority(&menu->skillIcons[i], 14);
    Alpha(&menu->skillIcons[i], 0);
    Surface_SetResource(&menu->skillIcons[i], 0x134000E);
    EnableSurface(&menu->skillIcons[i]);
}

static inline void ShowLockedMessage(EquipMenu *menu, int id)
{
    void *message = (void *)Chunk_Find(&menu->text, id);
    if (message)
        PopupDialog_SetText(&menu->dialog, (const char *)message, 0);
}

void EquipMenu_UpdateMain(EquipMenu *menu)
{
    switch (menu->state.phase) {
    case 0: {
        EquipMenuParams params = menu->params;
        params.startScroll = menu->savedScroll;
        params.startRow = menu->savedRow;
        if (!params.initialized.v) {
            Layout_Setup(&menu->layout, 0x413, 0x413, 0x132, 1, 1);
            Layout_SetFlags(&menu->layout, (unsigned int)g_PartUseKeyOffsets);
            Pos2 offset(0.0f, -2.0f);
            InitEquipParts(menu, offset);
            for (int i = 0; i < 5; i++) {
                Pos2 noPos0;
                InitCountMark(menu, i, noPos0);
            }
            for (int i = 0; i < 2; i++) {
                Pos2 noPos1;
                InitSlotIcon(menu, i, noPos1);
            }
            for (int i = 0; i < 2; i++) {
                Surface &surface = menu->effectIcons[i];
                Pos2 noPos2;
                noPos2.y = noPos2.x = 0.0f;
                (*(Pos2 *)&surface.pos) = noPos2;
                SetPriority(&surface, 14);
                Surface_SetResource(&menu->effectIcons[i], 0x1340000);
                EnableSurface(&menu->effectIcons[i]);
            }
            for (int i = 0; i < 2; i++) {
                Pos2 noPos3;
                InitSkillIcon(menu, i, noPos3);
            }
            for (int i = 0; i < 6; i++) {
                Pos2 noPos4;
                InitListRow(menu, i, noPos4);
            }
            ScrollBar_SetAdditive(&menu->scrollBar);
            EquipMenu_UpdateTab(menu);
        }
        Layout_PlayMotion(&menu->layout, 0, 1, 0);
        params.initialized.v = true;
        EquipMenu_SetParam(&menu->state, &params);
        Task_SetPhase(&menu->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            Task_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (MenuInput_IsCirclePressed(3)) {
            EquipMenuParams params = menu->params;
            params.scroll = 0;
            params.row = 0;
            EquipMenu_SetParam(&menu->state, &params);
            ListCursor_Reset(&menu->cursor);
            Task_SetPhase(&menu->state, 5);
        } else if (MenuInput_IsTrianglePressed(0)) {
            UnequipSelectedSlot(menu);
        } else if (MenuInput_IsSquarePressed(0)) {
            menu->helpTab = menu->helpTab == 0;
            EquipMenu_UpdateTab(menu);
            Se_Play(31);
        } else if (MenuInput_IsCrossPressed(0) == 1) {
            Se_Play(SE_CANCEL);
            Task_SetPhase(&menu->state, 3);
        } else {
            EquipMenuParams params = menu->params;
            int tab = params.slot;
            if (MenuInput_SelectUpDown(&tab, 1, 0, 1) && tab != params.slot) {
                params.slot = tab;
                PlaySlotMotion(menu, params);
            }
            EquipMenu_SetParam(&menu->state, &params);
        }
        break;
    case 3:
        EquipMenu_BindMotionParts(menu);
        Layout_PlayMotion(&menu->layout, 6, 1, 0);
        Task_SetPhase(&menu->state, 4);
        break;
    case 4:
        if (Layout_IsMotionStop(&menu->layout))
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        break;
    case 5:
        EquipMenu_BindMotionParts(menu);
        Layout_PlayMotion(&menu->layout, 5, 1, 0);
        Task_SetPhase(&menu->state, 6);
        break;
    case 6:
        if (Layout_IsMotionStop(&menu->layout))
            Task_SetPhase(&menu->state, 9);
        break;
    case 7:
        EquipMenu_BindMotionParts(menu);
        Layout_PlayMotion(&menu->layout, 5, 1, 1);
        Task_SetPhase(&menu->state, 8);
        break;
    case 8:
        Layout_GetFrame(&menu->layout);
        if (Layout_IsMotionStopAt(&menu->layout, 5) == 1) {
            Layout_ResetParts(&menu->layout);
            EquipMenuParams params = menu->params;
            PlaySlotMotion(menu, params);
            Layout_SkipToEnd(&menu->layout);
            Task_SetPhase(&menu->state, 2);
        }
        break;
    case 9: {
        EquipMenu_BindMotionParts(menu);
        Layout_PlayMotion(&menu->layout, 1, 1, 0);
        Task_SetPhase(&menu->state, 10);
        EquipMenu_HideIcons(menu);
        float count = Equip_CountOwnedValid();
        ScrollBar_SetupEx(&menu->scrollBar, 105.0f, count * 23.0f, 0xFFBA8914, count, 0xFF252117, 1, 14);
        break;
    }
    case 10:
        if (Layout_IsMotionStop(&menu->layout))
            Task_SetPhase(&menu->state, 11);
        break;
    case 11:
        if (!PopupDialog_IsOpen(&menu->dialog)) {
            if (MenuInput_IsCirclePressed(-1) == 1) {
                const EquipMenuParams *args = &menu->params;
                EquipEntry items[5];
                int count = Equip_ListOwned(items, 5, args->scroll);
                int se = 7;
                if (count > 0 && args->row < count) {
                    EquipEntry *entry = &items[args->row];
                    if (!Equip_IsEquipped(entry)) {
                        if (args->slot == 0) {
                            if (Equip_IsSlot0Locked()) {
                                ShowLockedMessage(menu, 10);
                            } else if (Equip_TrySetSlot0((EquipParam *)entry)) {
                                se = 24;
                                Task_SetPhase(&menu->state, 12);
                            }
                        } else if (args->slot == 1) {
                            if (Equip_IsSlot1Locked()) {
                                ShowLockedMessage(menu, 11);
                            } else if (Equip_TrySetSlot1((EquipParam *)entry)) {
                                se = 24;
                                Task_SetPhase(&menu->state, 12);
                            }
                        }
                    }
                }
                Se_Play(se);
            } else if (MenuInput_IsTrianglePressed(0)) {
                int se = 7;
                const EquipMenuParams *args = &menu->params;
                EquipEntry items[5];
                int count = Equip_ListOwned(items, 5, args->scroll);
                if (count > 0 && args->row < count) {
                    EquipEntry *entry = &items[args->row];
                    Addr slot0 = Equip_GetSlot0();
                    Addr slot1 = Equip_GetSlot1();
                    if (Equip_IsSame((EquipParam *)entry, (int *)slot0)) {
                        Equip_ClearSlot0();
                        se = 5;
                    } else if (Equip_IsSame((EquipParam *)entry, (int *)slot1)) {
                        Equip_ClearSlot1();
                        se = 5;
                    }
                }
                Se_Play(se);
            } else if (MenuInput_IsSquarePressed(0)) {
                menu->helpTab = menu->helpTab == 0;
                EquipMenu_UpdateTab(menu);
                Se_Play(31);
            } else if (MenuInput_IsCrossPressed(1) == 1) {
                Task_SetPhase(&menu->state, 12);
            }
            {
                MoveEquipCursor(menu);
            }
        }
        break;
    case 12:
        if (--menu->repeatDelay < 0) {
            Layout_PlayMotion(&menu->layout, 7, 1, 0);
            Task_SetPhase(&menu->state, 13);
            menu->repeatDelay = 4;
        }
        break;
    case 13:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            Task_SetPhase(&menu->state, 7);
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
    const char *a;
    const char *b;
    const char *c;

    Texts()
    {
        a = 0;
        b = 0;
        c = 0;
    }
};

inline int Id(const EquipMenuParams *equipMenuParams)
{
    const EquipMenuParams *params = equipMenuParams;
    return params->scroll;
}

void EquipMenu_DrawDetail(EquipMenu *equipMenu, EquipParam *equipParam)
{
    int hasText = 1;
    if (!equipParam)
        hasText = 0;
    EquipEntry slots[5];
    int count = Equip_ListOwned(slots, 5, Id(&(&equipMenu->params)[0]));
    const char *text = (const char *)Equip_GetSkillName(equipParam);
    const char *mp = (const char *)Command_FormatBoostMp(equipParam);
    if (count <= 0 || (!text && !mp && equipMenu->helpTab == 0))
        hasText = 0;
    int skillIcon1 = -1, skillIcon2 = -1;
    Equip_GetSkillIcons(equipParam, equipMenu->helpTab, (unsigned int *)&skillIcon1, (unsigned int *)&skillIcon2);
    Surface_SetResource(&equipMenu->skillIcons[0], skillIcon1);
    Surface_SetResource(&equipMenu->skillIcons[1], skillIcon2);
    if (hasText) {
        for (int i = 0; i < 2; i++) {
            Surface *surface = &equipMenu->effectIcons[i];
            surface->flags &= ~g_SurfaceHidden;
        }
        int effectIcon1 = -1, effectIcon2 = -1;
        Equip_GetEffectIcons(equipParam, equipMenu->helpTab, &effectIcon1, &effectIcon2);
        Surface_SetResource(&equipMenu->effectIcons[0], effectIcon1);
        Surface_SetResource(&equipMenu->effectIcons[1], effectIcon2);
        if (equipMenu->helpTab == 0) {
            int mpIcon = -1, effectIcon = -1;
            Equip_GetEffectIcons(equipParam, equipMenu->helpTab, &mpIcon, &effectIcon);
            P2 pos(-8.0f, 0.0f);
            Texts lines;
            Equip_FormatEffectText(equipParam, (char **)&lines.a, &lines.b, &lines.c);
            Layout_DrawTextNamed(&equipMenu->layout, g_EquipMenuFont04Part, &g_LayoutTextScale, mp, (const Vec2 *)&pos,
                16, 3, -1, false);
            Layout_DrawTextNamed(&equipMenu->layout, g_EquipMenuFont05Part, &g_LayoutTextScale, lines.a,
                (const Vec2 *)&pos, 16, 3, -1, false);
            Surface_SetResource(&equipMenu->effectIcons[0], effectIcon);
            pos.y = 21.0f;
            Equip_GetSkillTexts(equipParam, &lines.a, &lines.b, &lines.c);
            Layout_DrawTextNamed(&equipMenu->layout, g_EquipMenuFont04Part, &g_LayoutTextScale, text,
                (const Vec2 *)&pos, 16, 3, -1, false);
            Layout_DrawTextNamed(&equipMenu->layout, g_EquipMenuFont05Part, &g_LayoutTextScale, lines.a,
                (const Vec2 *)&pos, 16, 3, -1, false);
            Surface_SetResource(&equipMenu->effectIcons[1], mpIcon);
        } else {
            P2 pos(-8.0f, 0.0f);
            const char *help = equipParam->help, *help2 = equipParam->help2;
            Layout_DrawTextNamed(&equipMenu->layout, g_EquipMenuFont04Part, &g_LayoutTextScale, help,
                (const Vec2 *)&pos, 16, 3, -1, false);
            pos.y += 21.0f;
            Layout_DrawTextNamed(&equipMenu->layout, g_EquipMenuFont04Part, &g_LayoutTextScale, help2,
                (const Vec2 *)&pos, 16, 3, -1, false);
        }
        if (equipMenu->helpTab == 0 && text) {
            Layout_ShowPart(&equipMenu->layout, 0x2A, true);
            Addr skillData08 = Equip_GetSkillData08(equipParam);
            P2 pos(0.0f, 0.0f);
            Layout_ReadPartPos(&equipMenu->layout, g_EquipMenuMpNoPart, pos);
            pos.x -= g_LayoutTextScale.x * 0.5f;
            pos.y += g_LayoutTextScale.y * 0.75f;
            pos.Down(2.0f);
            LayoutColor color = Layout_GetPartColorNamed(&equipMenu->layout, g_EquipMenuMpNoPart);
            memset(g_EquipDetailMpText, 0, 64);
            sprintf(g_EquipDetailMpText, s_fmt_02d, skillData08);
            Layout_DrawText(&equipMenu->layout, (const Vec2 *)&pos, (const Vec2 *)&g_EquipDetailTextSize,
                g_EquipDetailMpText, color.word, 16, 3);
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
StateOf<EquipMenuParams> *EquipMenuState_Ctor(StateOf<EquipMenuParams> *owner)
{
    owner->state.current = EquipMenu_NoState_method;
    owner->state.previous = EquipMenu_NoState_method;
    owner->state.phase = 0;
    owner->params.scroll = 0;
    owner->params.row = 0;
    owner->params.startScroll = -1;
    owner->params.startRow = -1;
    owner->params.slot = 0;
    owner->params.f14 = 0;
    owner->params.started = 0;
    owner->params.initialized = 0;
    return owner;
}
}

void EquipMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void EquipMenu_CallState(const void *state, void *menu)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)menu), state);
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

void EquipMenu_BindMotionParts(EquipMenu *menu)
{
    Layout *layout = &menu->layout;
    Layout_ResetParts(layout);
    EquipMenuParams *params = &menu->params;
    if (params->slot == 1) {
        REF(const char) *ids = g_EquipMotionParts;
        const char *id = g_EquipMotionParts[0];
        Addr a = Layout_FindPart(layout, ids[1]), b = Layout_FindPart(layout, id);
        Layout_BindSwapX(layout, a, b);
        id = ids[2];
        a = Layout_FindPart(layout, ids[3]);
        b = Layout_FindPart(layout, id);
        Layout_BindSwapX(layout, a, b);
        id = ids[4];
        a = Layout_FindPart(layout, ids[5]);
        b = Layout_FindPart(layout, id);
        Layout_BindSwapMatrix(layout, a, b);
        id = ids[4];
        a = Layout_FindPart(layout, ids[5]);
        b = Layout_FindPart(layout, id);
        Layout_BindSwapAlpha(layout, a, b);
    }
}

inline void SetAlpha(Surface *surface, const LayoutColor &c)
{
    int v = surface->color;
    surface->color =
        ((((int)c.word >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void SetAlphaIf(Surface *surface, Addr shown, const LayoutColor &color)
{
    int old = surface->color;
    int red = ((old >> 16) & 0xFF) << 16, green = ((old >> 8) & 0xFF) << 8, blue = old & 0xFF;
    if (shown) {
        int argb = (((int)color.word >> 24) & 0xFF) << 24;
        argb |= red;
        argb |= green;
        argb |= blue;
        surface->color = argb;
    } else {
        int argb = 0;
        argb |= red;
        argb |= green;
        argb |= blue;
        surface->color = argb;
    }
}

inline void SetAlphaOf(Surface *surface, int source)
{
    int color = surface->color;
    int argb = ((source >> 24) & 0xFF) << 24;
    argb |= ((color >> 16) & 0xFF) << 16;
    argb |= ((color >> 8) & 0xFF) << 8;
    argb |= color & 0xFF;
    surface->color = argb;
}

inline void SetAlphaByte(Surface *surface, int alpha)
{
    surface->color = ((alpha & 0xFF) << 24) | (((surface->color >> 16) & 0xFF) << 16) |
                     (((surface->color >> 8) & 0xFF) << 8) | (surface->color & 0xFF);
}

void EquipMenu_Update(EquipMenu *menu)
{
    EquipMenu_CallState(&menu->state, menu);
    EquipMenuParams *params = &menu->params;
    EquipEntry slots[5];
    if (!EquipMenu_IsSecondListSelected(menu)) {
        Pos2 pos(0.0f, params->slot * 23.0f);
        Layout_SetPartOffsetNamed(&menu->layout, g_EquipMenuShar32x3210Part, (const Vec2 *)&pos);
        Layout_SetPartOffsetNamed(&menu->layout, g_EquipMenuCsl01Part, (const Vec2 *)&pos);
    } else {
        Pos2 pos(0.0f, (float)params->row * 21.0f);
        Layout_SetPartOffsetNamed(&menu->layout, g_EquipMenuShar32x3203Part, (const Vec2 *)&pos);
        Layout_SetPartOffsetNamed(&menu->layout, g_EquipMenuSharCsr00Part, (const Vec2 *)&pos);
    }
    Layout_Update(&menu->layout);
    MenuIndicator_Update(&menu->indicator);
    PopupDialog_Update((SvtSelect *)&menu->dialog);
    Equip_ListOwned(slots, 5, params->scroll);
    {
        Pos2 pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuEquipIcon01Part, pos);
        (*(Pos2 *)&menu->countMarks[5].pos) = pos;
        (*(Pos2 *)&menu->countMarks[7].pos) = pos;
        LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuEquipIcon01Part);
        SetAlpha(&menu->countMarks[5], color);
        SetAlphaIf(&menu->countMarks[7], Equip_GetSlot0(), color);
    }
    {
        Pos2 pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuEquipIcon02Part, pos);
        (*(Pos2 *)&menu->countMarks[6].pos) = pos;
        (*(Pos2 *)&menu->countMarks[8].pos) = pos;
        LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuEquipIcon02Part);
        SetAlpha(&menu->countMarks[6], color);
        SetAlphaIf(&menu->countMarks[8], Equip_GetSlot1(), color);
    }
    {
        Pos2 pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuCodeIcon00Part, pos);
        (*(Pos2 *)&menu->countMarks[9].pos) = pos;
        LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuCodeIcon00Part);
        SetAlpha(&menu->countMarks[9], color);
        Pos2 nextPos(pos.x, pos.y + 20.0f);
        (*(Pos2 *)&menu->countMarks[10].pos) = nextPos;
        LayoutColor copied = color;
        SetAlpha(&menu->countMarks[10], copied);
    }
    {
        LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuEqpColonPart);
        SetAlphaOf(&menu->countMarks[23], color.word);
        SetAlphaByte(&menu->countMarks[24], (int)color.word >> 24);
        Pos2 pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuEqpColonPart, pos);
        (*(Pos2 *)&menu->countMarks[23].pos) = pos;
        pos.y += 23.0f;
        (*(Pos2 *)&menu->countMarks[24].pos) = pos;
    }
    {
        LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuSharX00Part);
        int i = 0;
        while (i <= 4) {
            SetAlpha(&menu->countMarks[i], color);
            i++;
        }
    }
    {
        Pos2 pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuScrollbarPart, pos);
        ScrollBar_SetPos(&menu->scrollBar, &pos);
    }
    if (menu->finished == 1)
        EquipMenu_Close();
}

void EquipMenu_StaticInit(void)
{
    Vec2 layoutTextScale;
    float width;
    g_EquipText.data = 0;
    g_EquipText.size = 0;
    __record_needed_destruction(g_EquipGlobalDtorNode);
    layoutTextScale = g_LayoutTextScale;
    width = layoutTextScale.x;
    g_EquipDetailTextSize.x = width;
    g_EquipDetailTextSize.y = layoutTextScale.y;
}
