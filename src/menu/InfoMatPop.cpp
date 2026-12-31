#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/info_mat_pop.h"
#include "game/array_funcs.h"
#include "game/asset_buffer.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_state_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_mat_pop_global_funcs.h"
#include "game/info_mat_pop_globals.h"
#include "game/info_mat_pop_state_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/surface_funcs.h"
#include "game/surface_setup.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/title_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/chara_ids.h"

extern "C" {
extern const PartId g_InfoMatPopParts[5];
int __record_needed_destruction(int *, int *);
extern int g_InfoMatPopGlobalDtorNode;
extern REF(const char) g_InfoMatPopSharMtxIcon00Part;
extern ScreenStateFunc InfoMatPop_NoState_method;
extern const char s_interface_infomatpop_0000_dat[UNSIZED], s_interface_infomatpop_0000_mob[UNSIZED],
    s_interface_infomatpop_0000_txb[UNSIZED], s_interface_infomatpop_msg_bin[UNSIZED], s_pack_infomatrix_pop[UNSIZED],
    s_shar_mtx_icon_00[UNSIZED], s_shar_mtx_icon_01[UNSIZED], s_mtx_lv_00[UNSIZED], s_mtx_lv_01[UNSIZED],
    s_pack_infomatrix_pop_pak[UNSIZED];
extern char s_font_00_2[UNSIZED];
extern const ScreenStateFunc InfoMatPop_UpdateOpen_method;
}

unsigned char InfoMatPop_LoadAssets(void)
{
    AssetBuffer *assets = &g_InfoMatPopText;
    g_InfoMatPopText.data = 0;
    assets->size = 0;
    if (!LayoutRes_Load(s_interface_infomatpop_0000_dat, 0x412, (int)1))
        return 0;
    LayoutRes_CenterScripts(0x412);
    if (!ResTable_Add(s_interface_infomatpop_0000_mob, 0x412))
        return 0;
    if (!TexBank_Load((char *)s_interface_infomatpop_0000_txb, 0x139, 0))
        return 0;
    int loaded = FileRef_Load((Addr)s_interface_infomatpop_msg_bin, (FileRef *)&assets->data, (Addr)&assets->size);
    if (loaded != 0)
        goto success;
    return 0;
success:
    return 1;
}

void InfoMatPop_Unload(void)
{
    FileRef_Free((FileRef *)&g_InfoMatPopText);
    TexBank_Free(0x139);
    ResTable_Remove(0x412);
    LayoutRes_Unload(0x412);
}

struct T;

void InfoMatPop_OpenEx(int kind, int selection)
{
    if (!g_InfoMatPop && selection > 0) {
        T *pop = 0;
        T *created = (T *)Mem_New(0x230);
        if (created) {
            InfoMatPop_Ctor((InfoMatPop *)created, kind, selection, 1);
            pop = created;
        }
        g_InfoMatPop = (InfoMatPop *)pop;
    }
}

void InfoMatPop_Open(int kind, int selection)
{
    if (!g_InfoMatPop && selection > 0) {
        T *pop = 0;
        T *created = (T *)Mem_New(0x230);
        if (created) {
            InfoMatPop_Ctor((InfoMatPop *)created, kind, selection, 0);
            pop = created;
        }
        g_InfoMatPop = (InfoMatPop *)pop;
    }
}

void InfoMatPop_Close(void)
{
    if (g_InfoMatPop) {
        g_InfoMatPop->done = 1;
        g_InfoMatPop = 0;
    }
}

int InfoMatPop_IsOpen(void)
{
    return g_InfoMatPop != 0;
}

int InfoMatPop_IdToIndex(int charaId)
{
    switch (charaId) {
    case CHARA_ELIZABETH:
        return 0;
    case CHARA_PASSIONLIP:
        return 1;
    case CHARA_KARNA:
        return 2;
    case CHARA_ELIZABETH_2:
        return 3;
    case CHARA_MELTLILITH:
        return 4;
    case CHARA_BB:
        return 5;
    case 0xE:
        return 6;
    case CHARA_GILGAMESH:
        return 7;
    }
    return -1;
}

unsigned int InfoMatPop_IndexToId(UAddr index)
{
    switch (index) {
    case 0:
        return CHARA_ELIZABETH;
    case 1:
        return CHARA_PASSIONLIP;
    case 2:
        return CHARA_KARNA;
    case 3:
        return CHARA_ELIZABETH_2;
    case 4:
        return CHARA_MELTLILITH;
    case 5:
        return CHARA_BB;
    case 6:
        return 0xe;
    case 7:
        return CHARA_GILGAMESH;
    default:
        return 0xffffffff;
    }
}

int InfoMatPop_GetIndex(int charaId)
{
    return InfoMatPop_IdToIndex(charaId);
}

unsigned int InfoMatPop_GetLastFlag(unsigned int id, unsigned int *flag)
{
    int index;
    unsigned int firstFlags[6];
    unsigned int secondFlags[5];
    unsigned int lastFlag;
    unsigned int *lastFlagPtr;
    index = InfoMatPop_IdToIndex(id);
    lastFlagPtr = &lastFlag;
    if ((index < 0) || ((index = InfoMatPop_GetFlagTables(index, firstFlags, secondFlags), index == 0))) {
        return 0;
    }
    *flag = lastFlag;
    return 1;
}

void InfoMatPop_Draw(InfoMatPop *infoMatPop)
{
    if (infoMatPop->state.phase != 4) {
        int i;
        unsigned char *ch;
        Pos2 pos;
        Layout_Draw(&infoMatPop->layout);
        for (i = 0; i < infoMatPop->iconCount; i++)
            infoMatPop->icons[i].Draw();
        ch = (unsigned char *)Chunk_Find(&infoMatPop->text, 0);
        pos.x = 0;
        pos.y = g_LayoutTextOffsetY;
        Layout_DrawTextNamed(&infoMatPop->layout, s_font_00_2, (const Vec2 *)((float *)&g_LayoutTextScale),
            (const char *)ch, (const Vec2 *)&pos, 0, 3, -1, 0);
    }
}

InfoMatPop *InfoMatPop_Ctor(InfoMatPop *menu, int kind, int selection, int arg)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = InfoMatPop_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Surface), Surface_Ctor);
    void *sequence = &menu->state;
    InfoMatPopState_Ctor((ScreenState *)sequence);
    FileBuf_Ctor(&menu->text);

    menu->level = selection;
    menu->delay = 90;
    menu->iconCount = 0;
    menu->kind = arg;
    menu->f224 = kind;

    int flags[6] = {-1};
    int values[6] = {-1};
    if (InfoMatPop_GetFlagTables(InfoMatPop_GetIndex(kind), (unsigned int *)flags, (unsigned int *)values)) {
        int i;
        for (i = 0; i <= selection && i < 5; ++i) {
            if (flags[i] != -1)
                Flag_Set(flags[i], 1);
        }
    }

    Task_AddChild(g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    InfoMatPop_SetState((ScreenState *)sequence, InfoMatPop_UpdateOpen_method, 0);
    return menu;
}

void InfoMatPop_Dtor(InfoMatPop *pop, int flags)
{
    if (pop) {
        pop->vtable = InfoMatPop_vtable;
        FileBuf_Dtor((Addr)&pop->text, 2);
        InfoMatPopState_Dtor(&pop->state, 2);
        __vec_delete(&pop->icons, 4, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&pop->layout, 2);
        Task_Dtor((Task *)pop, 0);
        if (flags & 1)
            Mem_Free(pop);
    }
}

static inline void SetSixFlags(unsigned int *flags, int a, int b, int c, int d, int e, int f)
{
    flags[0] = a;
    flags[1] = b;
    flags[2] = c;
    flags[3] = d;
    flags[4] = e;
    flags[5] = f;
}

unsigned int InfoMatPop_GetFlagTables(UAddr group, unsigned int *shown, unsigned int *seen)
{
    if (shown != 0 && seen != 0) {
        SetSixFlags(shown, -1, -1, -1, -1, -1, -1);
        SetSixFlags(seen, -1, -1, -1, -1, -1, -1);
        switch (group) {
        case 0:
            SetSixFlags(shown, 0x84e, 0x861, 0x862, 0x863, 0x894, 0x8dc);
            SetSixFlags(seen, 0x88c, 0x864, 0x865, 0x866, 0x89c, 0x8cc);
            return 1;
        case 1:
            SetSixFlags(shown, 0x852, 0x86d, 0x86e, 0x86f, 0x896, 0x8de);
            SetSixFlags(seen, 0x88e, 0x870, 0x871, 0x872, 0x89e, 0x8ce);
            return 1;
        case 2:
            SetSixFlags(shown, 0x858, 0x87f, 0x880, 0x881, 0x899, 0x8e1);
            SetSixFlags(seen, 0x891, 0x882, 0x883, 0x884, 0x8a1, 0x8d1);
            return 1;
        case 3:
            SetSixFlags(shown, 0x856, 0x879, 0x87a, 0x87b, 0x898, 0x8e0);
            SetSixFlags(seen, 0x890, 0x87c, 0x87d, 0x87e, 0x8a0, 0x8d0);
            return 1;
        case 4:
            SetSixFlags(shown, 0x854, 0x873, 0x874, 0x875, 0x897, 0x8df);
            SetSixFlags(seen, 0x88f, 0x876, 0x877, 0x878, 0x89f, 0x8cf);
            return 1;
        case 5:
            SetSixFlags(shown, 0x84c, 0x85b, 0x85c, 0x85d, 0x893, 0x8db);
            SetSixFlags(seen, 0x88b, 0x85e, 0x85f, 0x860, 0x89b, 0x8cb);
            return 1;
        case 6:
            SetSixFlags(shown, 0x850, 0x867, 0x868, 0x869, 0x895, 0x8dd);
            SetSixFlags(seen, 0x88d, 0x86a, 0x86b, 0x86c, 0x89d, 0x8cd);
            return 1;
        case 7:
            SetSixFlags(shown, 0x85a, 0x885, 0x886, 0x887, 0x89a, 0x8e2);
            SetSixFlags(seen, 0x892, 0x888, 0x889, 0x88a, 0x8a2, 0x8d2);
            return 1;
        }
    }
    return 0;
}

inline void AddFlag(GameState *state, int flag)
{
    state->flags |= flag;
}

inline void RemoveFlag(GameState *state, int flag)
{
    state->flags &= ~flag;
}

inline void Init(Surface *surface, int pri)
{
    surface->priority = pri;
    surface->enabled = 1;
    Surface_SetResource(surface, -1);
}

inline int Cap(int count)
{
    if (count >= 5)
        count = 4;
    return count;
}

static inline void StartPopup(InfoMatPop *pop, int &iconCount, int &wanted)
{
    for (int i = 0; i < 4; i++)
        Init(&pop->icons[i], 14);
    wanted = Cap(wanted);
    {
        iconCount = wanted;
        for (int i = 0; i < iconCount; i++) {
            if (wanted == 4)
                Surface_SetResource(&pop->icons[i], 0x1340015);
            else
                Surface_SetResource(&pop->icons[i], 0x1340014);
        }
        pop->iconCount = iconCount;
    }
    FileRef_Set((PopupDialog *)&pop->text, (*(int *)&g_InfoMatPopText.data), g_InfoMatPopText.size);
    GameState_Set(1);
    AddFlag(&g_GameState, 0x20000000);
    InfoMatPop_SetPhase(&pop->state, 3);
}

void InfoMatPop_UpdateOpen(InfoMatPop *pop)
{
    switch (pop->state.phase) {
    case 0:
        Pak_Request(s_pack_infomatrix_pop, 0, -1, 0, 0);
        InfoMatPop_SetPhase(&pop->state, 1);
        break;
    case 1:
        if (Pak_PendingCount() == 0) {
            if (InfoMatPop_LoadAssets())
                InfoMatPop_SetPhase(&pop->state, 2);
            else {
                InfoMatPop_SetPhase(&pop->state, 6);
            }
        }
        break;
    case 2: {
        Layout_Setup(&pop->layout, 0x412, 0x412, 0x139, false, true);
        for (unsigned int i = 0; i < 5; i++)
            Layout_SetPartNamed(&pop->layout, g_InfoMatPopParts[i].name, g_InfoMatPopParts[i].id);
        if (pop->kind == 0)
            Layout_SetPart(&pop->layout, 9, 0x1390010);
        else
            Layout_SetPart(&pop->layout, 9, 0x139000E);
        Layout_ShowPartImageNamed(&pop->layout, s_font_00_2, false);
        Layout_ShowPartImage(&pop->layout, 13, false);
        Layout_ShowPartImageNamed(&pop->layout, s_shar_mtx_icon_00, false);
        Layout_ShowPartImageNamed(&pop->layout, s_shar_mtx_icon_01, false);
        Layout_PlayMotion(&pop->layout, 0, 1, 0);
        int unused = 0;
        int level;
        level = pop->kind == 1 ? pop->level : InfoMatrix_GetFirstLevel();
        switch (level) {
        case 1:
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_00, 0x1390001);
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_01, 0x1390002);
            break;
        case 2:
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_00, 0x1390002);
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_01, 0x1390003);
            break;
        case 3:
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_00, 0x1390003);
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_01, 0x1390004);
            break;
        case 4:
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_00, 0x1390004);
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_01, 0x1390005);
            break;
        }
        StartPopup(pop, unused, level);
        break;
    }
    case 3:
        if (Layout_GetFrame(&pop->layout) == 0x24)
            Se_Play(0x19);
        if (Layout_IsMotionStop(&pop->layout) == 1) {
            Layout_TryPlayMotion(&pop->layout, 1, 1, 0);
            InfoMatPop_SetPhase(&pop->state, 4);
        }
    case 4:
        if (pop->delay > 0) {
            pop->delay--;
            if (pop->delay <= 0)
                Layout_ShowPartImage(&pop->layout, 13, true);
        }
        if (MenuInput_IsCirclePressed(-1)) {
            if (pop->delay <= 0) {
                Layout_PlayMotion(&pop->layout, 2, 1, 0);
                InfoMatPop_SetPhase(&pop->state, 5);
                Se_Play(SE_CONFIRM);
            }
        }
        break;
    case 5:
        if (Layout_IsMotionStop(&pop->layout) == 1) {
            RemoveFlag(&g_GameState, 0x20000000);
            GameState_Set(0);
            Layout_Release(&pop->layout);
            InfoMatPop_SetPhase(&pop->state, 6);
        }
        break;
    case 6:
        InfoMatPop_Unload();
        Pak_Release((Addr)s_pack_infomatrix_pop_pak);
        InfoMatPop_SetPhase(&pop->state, 7);
        break;
    case 7:
        InfoMatPop_Close();
        break;
    }
}

void InfoMatPop_StaticInit(void)
{
    g_InfoMatPopText.data = 0;
    g_InfoMatPopText.size = 0;
    __record_needed_destruction(&g_InfoMatPopGlobalDtorNode, (int *)&g_InfoMatPopText);
}

void InfoMatPopGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

ScreenState *InfoMatPopState_Ctor(ScreenState *screenState)
{
    screenState->current = InfoMatPop_NoState_method;
    screenState->previous = InfoMatPop_NoState_method;
    screenState->phase = 0;
    return screenState;
}

void InfoMatPopState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

typedef void (InfoMatPop::*Fn)();

void InfoMatPop_CallState(const void *state, InfoMatPop *infoMatPop)
{
    if (HAS_METHOD(state))
        CALL_METHOD(infoMatPop, state);
}

void InfoMatPop_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void InfoMatPop_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    InfoMatPop_SetStateRef(state, &copy, force);
}

void InfoMatPop_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
}

inline void SetAlpha(Surface *surf, int a)
{
    int color = surf->color;
    surf->color =
        (((a >> 24) & 0xFF) << 24) | (((color >> 16) & 0xFF) << 16) | (((color >> 8) & 0xFF) << 8) | (color & 0xFF);
}

void InfoMatPop_Update(InfoMatPop *infoMatPop)
{
    InfoMatPop_CallState(&infoMatPop->state, infoMatPop);
    Layout *layout = &infoMatPop->layout;
    Layout_Update(layout);
    const char *name = g_InfoMatPopSharMtxIcon00Part;
    Vec2WA pos;
    pos.x = 0;
    pos.y = 0;
    Layout_GetPartPos(layout, (Addr)(void *)Layout_FindPart(layout, name), (Vec2 *)&pos);
    pos.x -= 8.0f;
    pos.y -= 8.0f;
    LayoutColor partColor = Layout_GetPartColorNamed(layout, name);
    LayoutColor levelColor = Layout_GetPartColorNamed(layout, s_mtx_lv_01);
    for (int i = 0; i < infoMatPop->iconCount; i++) {
        if (i == infoMatPop->iconCount - 1)
            SetAlpha(&infoMatPop->icons[i], levelColor.word);
        else
            SetAlpha(&infoMatPop->icons[i], partColor.word);
        (*(Vec2WA *)&infoMatPop->icons[i]) = pos;
        pos.x += 14.0f;
    }
}
