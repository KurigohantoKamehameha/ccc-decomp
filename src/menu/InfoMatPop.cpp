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

extern "C" {
extern const PartId g_InfoMatPopParts[5];
int __record_needed_destruction(int *, int *);
extern int g_InfoMatPopGlobalDtorNode;
extern void Layout_DrawTextNamed(void *, char *, float *, unsigned char *, Pos2 *, int, int, int, int);
extern const char *g_InfoMatPopSharMtxIcon00Part;
extern ScreenStateFunc InfoMatPop_NoState_method;
extern const char s_interface_infomatpop_0000_dat[1], s_interface_infomatpop_0000_mob[1],
    s_interface_infomatpop_0000_txb[1], s_interface_infomatpop_msg_bin[1], s_pack_infomatrix_pop[1],
    s_shar_mtx_icon_00[1], s_shar_mtx_icon_01[1], s_mtx_lv_00[1], s_mtx_lv_01[1], s_pack_infomatrix_pop_pak[1];
extern char s_font_00_2[1];
extern const ScreenStateFunc InfoMatPop_UpdateOpen_method;
}

unsigned char InfoMatPop_LoadAssets(void)
{
    AssetBuffer *assets = ((AssetBuffer *)&g_InfoMatPopText);
    ((AssetBuffer *)&g_InfoMatPopText)->data = 0;
    assets->size = 0;
    if (!LayoutRes_Load(s_interface_infomatpop_0000_dat, 0x412, (void *)1))
        return 0;
    LayoutRes_CenterScripts(0x412);
    if (!ResTable_Add(s_interface_infomatpop_0000_mob, 0x412))
        return 0;
    if (!TexBank_Load((char *)s_interface_infomatpop_0000_txb, 0x139, 0))
        return 0;
    int loaded = FileRef_Load((int)s_interface_infomatpop_msg_bin, (FileRef *)&assets->data, (int)&assets->size);
    if (loaded != 0)
        goto success;
    return 0;
success:
    return 1;
}

void InfoMatPop_Unload(void)
{
    FileRef_Free((FileRef *)(&g_InfoMatPopText));
    TexBank_Free(0x139);
    ResTable_Remove(0x412);
    LayoutRes_Unload(0x412);
}

struct T;

void InfoMatPop_OpenEx(int kind, int selection)
{
    if (!g_InfoMatPop && selection > 0) {
        T *r = 0;
        T *p = (T *)Mem_New(0x230);
        if (p) {
            InfoMatPop_Ctor((InfoMatPop *)p, kind, selection, 1);
            r = p;
        }
        g_InfoMatPop = (InfoMatPop *)r;
    }
}

void InfoMatPop_Open(int kind, int selection)
{
    if (!g_InfoMatPop && selection > 0) {
        T *r = 0;
        T *p = (T *)Mem_New(0x230);
        if (p) {
            InfoMatPop_Ctor((InfoMatPop *)p, kind, selection, 0);
            r = p;
        }
        g_InfoMatPop = (InfoMatPop *)r;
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

int InfoMatPop_IdToIndex(int a)
{
    switch (a) {
    case 0x24:
        return 0;
    case 0x22:
        return 1;
    case 0x29:
        return 2;
    case 0x25:
        return 3;
    case 0x23:
        return 4;
    case 0x27:
        return 5;
    case 0xE:
        return 6;
    case 0x14:
        return 7;
    }
    return -1;
}

unsigned int InfoMatPop_IndexToId(unsigned int param_1)
{
    switch (param_1) {
    case 0:
        return 0x24;
    case 1:
        return 0x22;
    case 2:
        return 0x29;
    case 3:
        return 0x25;
    case 4:
        return 0x23;
    case 5:
        return 0x27;
    case 6:
        return 0xe;
    case 7:
        return 0x14;
    default:
        return 0xffffffff;
    }
}

int InfoMatPop_GetIndex(int a)
{
    return InfoMatPop_IdToIndex(a);
}

unsigned int InfoMatPop_GetLastFlag(unsigned int param_1, unsigned int *param_2)
{
    int iVar1;
    unsigned int auStack_40[6];
    unsigned int auStack_28[5];
    unsigned int local_14;
    unsigned int *new_var;
    iVar1 = InfoMatPop_IdToIndex(param_1);
    new_var = &local_14;
    if ((iVar1 < 0) || ((iVar1 = InfoMatPop_GetFlagTables(iVar1, auStack_40, auStack_28), iVar1 == 0))) {
        return 0;
    }
    *param_2 = *(&local_14);
    return 1;
}

struct B0 {
    char p[0x44];
    virtual void v0();
    virtual void v1();
};

struct B : B0 {
    char q[0x50 - 0x48];
};

struct O {
    char p[0x50];
    char layout[0x60];
    B b[4];
    char q[0x200 - 0x1F0];
    int phase;
    char r[4];
    char text[0x14];
    int iconCount;
};

void InfoMatPop_Draw(void *o)
{
    if (((O *)o)->phase != 4) {
        int i;
        unsigned char *ch;
        Pos2 c;
        Layout_Draw((Layout *)(((O *)o)->layout));
        for (i = 0; i < ((O *)o)->iconCount; i++)
            ((O *)o)->b[i].v1();
        ch = (unsigned char *)Chunk_Find(((O *)o)->text, 0);
        c.x = 0;
        c.y = g_LayoutTextOffsetY;
        Layout_DrawTextNamed(((O *)o)->layout, s_font_00_2, ((float *)&g_LayoutTextScale), ch, &c, 0, 3, -1, 0);
    }
}

InfoMatPop *InfoMatPop_Ctor(InfoMatPop *menu, int kind, int selection, int arg)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = (void *)InfoMatPop_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Surface), Surface_Ctor);
    void *sequence = ((char *)&menu->state);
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

    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    InfoMatPop_SetState((ScreenState *)sequence, InfoMatPop_UpdateOpen_method, 0);
    return menu;
}

void InfoMatPop_Dtor(InfoMatPop *pop, int f)
{
    if (pop) {
        pop->vtable = (void *)InfoMatPop_vtable;
        FileBuf_Dtor((int)((char *)&pop->text), 2);
        InfoMatPopState_Dtor(((char *)&pop->state), 2);
        __vec_delete(((char *)&pop->icons), 4, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&pop->layout, 2);
        Task_Dtor((Task *)pop, 0);
        if (f & 1)
            Mem_Free(pop);
    }
}

unsigned int InfoMatPop_GetFlagTables(unsigned int param_1, unsigned int *param_2, unsigned int *param_3)
{
    unsigned int uVar1;
    if ((param_2 != (unsigned int *)0x0) && (param_3 != (unsigned int *)0x0)) {
        *param_2 = 0xffffffff;
        param_2[1] = 0xffffffff;
        param_2[2] = 0xffffffff;
        param_2[3] = 0xffffffff;
        param_2[4] = 0xffffffff;
        param_2[5] = 0xffffffff;
        *param_3 = 0xffffffff;
        param_3[1] = 0xffffffff;
        param_3[2] = 0xffffffff;
        param_3[3] = 0xffffffff;
        param_3[4] = 0xffffffff;
        param_3[5] = 0xffffffff;
        ;
        switch (param_1) {
        case 0:
            *param_2 = 0x84e;
            param_2[1] = 0x861;
            param_2[2] = 0x862;
            param_2[3] = 0x863;
            param_2[4] = 0x894;
            param_2[5] = 0x8dc;
            *param_3 = 0x88c;
            param_3[1] = 0x864;
            param_3[2] = 0x865;
            param_3[3] = 0x866;
            param_3[4] = 0x89c;
            param_3[5] = 0x8cc;
            return 1;

        case 1:
            *param_2 = 0x852;
            param_2[1] = 0x86d;
            param_2[2] = 0x86e;
            param_2[3] = 0x86f;
            param_2[4] = 0x896;
            param_2[5] = 0x8de;
            *param_3 = 0x88e;
            param_3[1] = 0x870;
            param_3[2] = 0x871;
            param_3[3] = 0x872;
            param_3[4] = 0x89e;
            param_3[5] = 0x8ce;
            return 1;

        case 2:
            *param_2 = 0x858;
            param_2[1] = 0x87f;
            param_2[2] = 0x880;
            param_2[3] = 0x881;
            param_2[4] = 0x899;
            param_2[5] = 0x8e1;
            *param_3 = 0x891;
            param_3[1] = 0x882;
            param_3[2] = 0x883;
            param_3[3] = 0x884;
            param_3[4] = 0x8a1;
            param_3[5] = 0x8d1;
            return 1;

        case 3:
            *param_2 = 0x856;
            param_2[1] = 0x879;
            param_2[2] = 0x87a;
            param_2[3] = 0x87b;
            param_2[4] = 0x898;
            param_2[5] = 0x8e0;
            *param_3 = 0x890;
            param_3[1] = 0x87c;
            param_3[2] = 0x87d;
            param_3[3] = 0x87e;
            param_3[4] = 0x8a0;
            param_3[5] = 0x8d0;
            return 1;

        case 4:
            *param_2 = 0x854;
            param_2[1] = 0x873;
            param_2[2] = 0x874;
            param_2[3] = 0x875;
            param_2[4] = 0x897;
            param_2[5] = 0x8df;
            *param_3 = 0x88f;
            param_3[1] = 0x876;
            param_3[2] = 0x877;
            param_3[3] = 0x878;
            param_3[4] = 0x89f;
            param_3[5] = 0x8cf;
            return 1;

        case 5:
            *param_2 = 0x84c;
            param_2[1] = 0x85b;
            param_2[2] = 0x85c;
            param_2[3] = 0x85d;
            param_2[4] = 0x893;
            param_2[5] = 0x8db;
            *param_3 = 0x88b;
            param_3[1] = 0x85e;
            param_3[2] = 0x85f;
            param_3[3] = 0x860;
            param_3[4] = 0x89b;
            param_3[5] = 0x8cb;
            return 1;

        case 6:
            *param_2 = 0x850;
            param_2[1] = 0x867;
            param_2[2] = 0x868;
            param_2[3] = 0x869;
            param_2[4] = 0x895;
            param_2[5] = 0x8dd;
            *param_3 = 0x88d;
            param_3[1] = 0x86a;
            param_3[2] = 0x86b;
            param_3[3] = 0x86c;
            param_3[4] = 0x89d;
            param_3[5] = 0x8cd;
            return 1;

        case 7:
            *param_2 = 0x85a;
            param_2[1] = 0x885;
            param_2[2] = 0x886;
            param_2[3] = 0x887;
            param_2[4] = 0x89a;
            param_2[5] = 0x8e2;
            *param_3 = 0x892;
            param_3[1] = 0x888;
            param_3[2] = 0x889;
            param_3[3] = 0x88a;
            param_3[4] = 0x8a2;
            param_3[5] = 0x8d2;
            return 1;
        }
    }
    return 4 * 0;
}

inline void On(GameState *self, int f)
{
    self->flags |= f;
}

inline void Off(GameState *self, int f)
{
    self->flags &= ~f;
}

inline void Init(Surface *surface, int pri)
{
    surface->priority = pri;
    surface->enabled = 1;
    Surface_SetResource(surface, -1);
}

inline int Cap(int n)
{
    if (n >= 5)
        n = 4;
    return n;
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
        int k = 0;
        int n;
        n = pop->kind == 1 ? pop->level : InfoMatrix_GetFirstLevel();
        switch (n) {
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
        for (int i = 0; i < 4; i++)
            Init(&pop->icons[i], 14);
        n = Cap(n);
        {
            k = n;
            for (int i = 0; i < k; i++) {
                if (n == 4)
                    Surface_SetResource(&pop->icons[i], 0x1340015);
                else
                    Surface_SetResource(&pop->icons[i], 0x1340014);
            }
            pop->iconCount = k;
        }
        FileRef_Set((PopupDialog *)&pop->text, (*(int *)&g_InfoMatPopText.data), g_InfoMatPopText.size);
        GameState_Set(1);
        On(&g_GameState, 0x20000000);
        InfoMatPop_SetPhase(&pop->state, 3);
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
            Off(&g_GameState, 0x20000000);
            GameState_Set(0);
            Layout_Release(&pop->layout);
            InfoMatPop_SetPhase(&pop->state, 6);
        }
        break;
    case 6:
        InfoMatPop_Unload();
        Pak_Release((int)s_pack_infomatrix_pop_pak);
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

struct O;
typedef void (O::*Fn)();

void InfoMatPop_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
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

void InfoMatPop_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

inline void SetAlpha(Surface *surf, int a)
{
    int c = surf->color;
    surf->color = (((a >> 24) & 0xFF) << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF);
}

void InfoMatPop_Update(InfoMatPop *infoMatPop)
{
    InfoMatPop_CallState(((char *)&infoMatPop->state), infoMatPop);
    Layout *lay = &infoMatPop->layout;
    Layout_Update(lay);
    const char *name = g_InfoMatPopSharMtxIcon00Part;
    Vec2WA pos;
    pos.x = 0;
    pos.y = 0;
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart(lay, name), (Vec2 *)&pos);
    pos.x -= 8.0f;
    pos.y -= 8.0f;
    LayoutColor a = Layout_GetPartColorNamed(lay, name);
    LayoutColor b = Layout_GetPartColorNamed(lay, s_mtx_lv_01);
    for (int i = 0; i < infoMatPop->iconCount; i++) {
        if (i == infoMatPop->iconCount - 1)
            SetAlpha((Surface *)&infoMatPop->icons[i], b.word);
        else
            SetAlpha((Surface *)&infoMatPop->icons[i], a.word);
        (*(Vec2WA *)&infoMatPop->icons[i]) = pos;
        pos.x += 14.0f;
    }
}
