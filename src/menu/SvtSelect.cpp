#include "game/svt_select.h"
#include "game/chara_ids.h"
#include "game/chara_param_funcs.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flags.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/level_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/screen_state.h"
#include "game/servant_param_funcs.h"
#include "game/state_of.h"
#include "game/story_vars.h"
#include "game/svt_select_funcs.h"
#include "game/svt_select_globals.h"
#include "game/svt_select_state_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/var_funcs.h"
#include "game/vec_copy.h"

extern "C" {
extern const char *g_SvtSelectHelpPart;
extern StateOf<SvtSelectParams> *SvtSelectState_Ctor(StateOf<SvtSelectParams> *s);
extern ScreenStateFunc SvtSelect_NoState_method;
extern const ScreenStateFunc SvtSelect_UpdateOpen_method, SvtSelect_UpdateMain_method, SvtSelect_UpdateClose_method,
    SvtSelect_LoadAssets_method, SvtSelect_Unload_method, SvtSelect_Finish_method;
extern char s_interface_svtselect_msg_bin[1], s_interface_svtselect_svt_select_dat[1],
    s_interface_svtselect_svt_select_mob[1], s_interface_svtselect_svt_select_txb[1];
}

bool SvtSelect_Open(void)
{
    if (!g_SvtSelect) {
        struct SvtSelect *svtSelect = 0;
        struct SvtSelect *created = (struct SvtSelect *)Mem_New(0x210);
        if (created) {
            SvtSelect_Ctor(created);
            svtSelect = created;
        }
        g_SvtSelect = svtSelect;
    }
    return g_SvtSelect != 0;
}

void SvtSelect_Close(void)
{
    if (g_SvtSelect) {
        g_SvtSelect->done = 1;
        g_SvtSelect = 0;
    }
}

int SvtSelect_IsDone(void)
{
    return (*(unsigned int *)&g_SvtSelect) < 1;
}

void SvtSelect_Update(SvtSelect *select)
{
    SvtSelect_CallState(((SvtSelect *)&select->state), select);
    Layout_Update(&select->layout);
    PopupDialog_Update(((SvtSelect *)&select->dialog));
    SvtSelectParams *params = &select->params;
    if (params->finished == 1)
        SvtSelect_Close();
}

void SvtSelect_Draw(SvtSelect *dialog)
{
    ScreenState *state = &dialog->state;
    if (SvtSelect_IsState(state, SvtSelect_UpdateOpen_method) ||
        SvtSelect_IsState(state, SvtSelect_UpdateMain_method) ||
        SvtSelect_IsState(state, SvtSelect_UpdateClose_method)) {
        Layout_Draw(&dialog->layout);
        PopupDialog_Draw(&dialog->dialog);
        SvtSelectParams *ref = (&dialog->params);
        const char *text = (const char *)(Chunk_Find((int *)(((char *)&dialog->text)), ref->cursor));
        if (text) {
            LayoutColor color = Layout_GetPartColorNamed(&dialog->layout, g_SvtSelectHelpPart);
            Pos2 pos(0.0f, 0.0f);
            Layout_GetPartPos(&dialog->layout, Layout_FindPart(&dialog->layout, g_SvtSelectHelpPart), (Vec2 *)&pos);
            pos.y += (*(Size2 *)&g_LayoutTextScale).h * 0.5f;
            Layout_DrawText(&dialog->layout, (const Vec2 *)&pos, (const Vec2 *)((Size2 *)&g_LayoutTextScale), text,
                color.word, 0, 3);
        }
    }
}

SvtSelect *SvtSelect_Ctor(SvtSelect *select)
{
    Task_Ctor((Task *)select, 0);
    select->vtable = &SvtSelect_vtable;
    Layout_Init(&select->layout);
    SvtSelectState_Ctor((StateOf<SvtSelectParams> *)&select->state);
    FileBuf_Ctor(&select->text);
    PopupDialog_Ctor(&select->dialog);
    Task_AddChild(g_RootTask, (Task *)select);
    Task_SetPriority((Task *)select, 7);
    SvtSelect_SetState(&select->state, SvtSelect_LoadAssets_method, 0);
    g_GameState.flags |= GAME_SCREEN_OPEN;
    return select;
}

void SvtSelect_Dtor(SvtSelect *select, unsigned int flags)
{
    if (select) {
        select->vtable = &SvtSelect_vtable;
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        PopupDialog_Dtor(&select->dialog, 2);
        FileBuf_Dtor((int)((char *)&select->text), 2);
        SvtSelectState_Dtor(((char *)&select->state), 2);
        Layout_Delete(&select->layout, 2);
        Task_Dtor((Task *)select, 0);
        if (flags & 1)
            Mem_Free(select);
    }
}

void SvtSelect_LoadAssets(SvtSelect *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0:
        g_SvtSelectText.data = 0;
        g_SvtSelectText.size = 0;
        if (!LayoutRes_Load(s_interface_svtselect_svt_select_dat, 0x402, (int)1) ||
            !ResTable_Add(s_interface_svtselect_svt_select_mob, 0x400) ||
            !TexBank_Load(s_interface_svtselect_svt_select_txb, 0x296, 0)) {
            SvtSelect_SetState(&menu->state, SvtSelect_Unload_method, 0);
        } else {
            if (!LayoutRes_CenterScripts(0x402)) {
                SvtSelect_SetState(&menu->state, SvtSelect_Unload_method, 0);
                return;
            }
            SvtSelect_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(
                (int)s_interface_svtselect_msg_bin, (FileRef *)&g_SvtSelectText.data, (int)&g_SvtSelectText.size)) {
            SvtSelect_SetState(&menu->state, SvtSelect_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_SvtSelectText.data, g_SvtSelectText.size);
            SvtSelect_SetState(&menu->state, SvtSelect_UpdateOpen_method, 0);
        }
        break;
    }
}

typedef struct Pair {
    int a, b;
} Pair;

extern "C" {
extern Pair g_SvtSelectParts[7];
}

void SvtSelect_UpdateOpen(SvtSelect *svtSelect)
{
    switch (svtSelect->state.phase) {
    case 0: {
        Layout *layout = &svtSelect->layout;
        Layout_Setup(layout, 0x402, 0x400, 0x296, 0, 1);
        unsigned int i = 0;
        Pair *entry = g_SvtSelectParts;
        do {
            Layout_SetPartNamed(layout, (const char *)entry->a, entry->b);
            ++i;
            ++entry;
        } while (i < 7);
        Layout_PlayMotion(layout, 0, 1, 0);
        SvtSelect_SetPhase(&svtSelect->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&svtSelect->layout))
            SvtSelect_SetState(&svtSelect->state, SvtSelect_UpdateMain_method, 0);
        break;
    }
}

void SvtSelect_Unload(SvtSelect *svtSelect)
{
    Layout_Release(&svtSelect->layout);
    TexBank_Free(0x296);
    ResTable_Remove(0x400);
    LayoutRes_Unload(0x402);
    FileRef_Free((FileRef *)&g_SvtSelectText);
    g_SvtSelectText.data = 0;
    g_SvtSelectText.size = 0;
    SvtSelect_SetState(&svtSelect->state, SvtSelect_Finish_method, 0);
}

void SvtSelect_Finish(SvtSelect *select)
{
    struct SvtSelectParams t;
    t.cursor = select->params.cursor;
    t.finished.v = true;
    SvtSelect_SetParam(((char *)&select->state), (const SvtSelectParams *)&t);
}

inline void Serv(int v)
{
    g_Save.servantId = v;
    g_Save.chosenServantId = v;
}

void SvtSelect_UpdateMain(SvtSelect *svtSelect)
{
    switch (svtSelect->state.phase) {
    case 0:
        int prev = svtSelect->params.cursor;
        SvtSelectParams info;
        info.cursor = prev;
        info.finished.v = svtSelect->params.finished.v;
        int cur = prev;
        if (MenuInput_IsCirclePressed(3)) {
            switch (cur) {
            case 0:
                Serv(0x11);
                break;
            case 1:
                Serv(0x12);
                break;
            case 2:
                Serv(0x13);
                break;
            case 3:
                Serv(0x14);
                break;
            }
            Var_Set(VAR_SERVANT_ID, g_Save.servantId);
            PopupDialog_SetNoPause(&svtSelect->dialog, 0);
            PopupDialog_SetLayer(&svtSelect->dialog, 1);
            PopupDialog_SetMode(&svtSelect->dialog, 4);
            svtSelect->dialog.yesSound = 0x2D9;
            int id = 10;
            if (g_Save.servantId == CHARA_ARCHER && g_Save.playerId == 0) {
                PopupDialog_SetMode(&svtSelect->dialog, 6);
                id = 11;
            }
            PopupDialog_SetText(&svtSelect->dialog, (const char *)Chunk_Find(&svtSelect->text, id), 0);
            SvtSelect_SetPhase(&svtSelect->state, 1);
        } else {
            int r = MenuInput_SelectUpDownWrap((Selection *)&cur, 3, 0);
            if (r == 2) {
                info.cursor = cur;
                SvtSelect_SetParam(&svtSelect->state, (const SvtSelectParams *)&info);
                if (prev == 0 && cur == 1)
                    Layout_PlayMotion(&svtSelect->layout, 1, 1, 0);
                else if (prev == 1 && cur == 2)
                    Layout_PlayMotion(&svtSelect->layout, 2, 1, 0);
                else if (prev == 2 && cur == 3)
                    Layout_PlayMotion(&svtSelect->layout, 3, 1, 0);
                else if (prev == 3 && cur == 0)
                    Layout_PlayMotion(&svtSelect->layout, 4, 1, 0);
            } else if (r == 1) {
                info.cursor = cur;
                SvtSelect_SetParam(&svtSelect->state, (const SvtSelectParams *)&info);
                if (prev == 0 && cur == 3)
                    Layout_PlayMotion(&svtSelect->layout, 5, 1, 0);
                else if (prev == 3 && cur == 2)
                    Layout_PlayMotion(&svtSelect->layout, 6, 1, 0);
                else if (prev == 2 && cur == 1)
                    Layout_PlayMotion(&svtSelect->layout, 7, 1, 0);
                else if (prev == 1 && cur == 0)
                    Layout_PlayMotion(&svtSelect->layout, 8, 1, 0);
            }
        }
        break;
    case 1:
        int r = svtSelect->dialog.state;
        if (r == 3) {
            if (svtSelect->dialog.choice == 0)
                SvtSelect_SetState(&svtSelect->state, SvtSelect_UpdateClose_method, 0);
            else
                SvtSelect_SetPhase(&svtSelect->state, 0);
        } else if (r == 0) {
            SvtSelect_SetPhase(&svtSelect->state, 0);
        }
        break;
    }
}

void SvtSelect_StaticInit(void)
{
    g_SvtSelectText.data = 0;
    g_SvtSelectText.size = 0;
}

extern "C" {
StateOf<SvtSelectParams> *SvtSelectState_Ctor(StateOf<SvtSelectParams> *s)
{
    s->state.current = SvtSelect_NoState_method;
    s->state.previous = SvtSelect_NoState_method;
    s->state.phase = 0;
    s->params.cursor = 0;
    s->params.finished = 0;
    return s;
}
}

void SvtSelectState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void SvtSelect_CallState(const SvtSelect *svtSelect, SvtSelect *svtSelect2)
{
    if (*((const Fn *)svtSelect))
        (((O *)svtSelect2)->**((const Fn *)svtSelect))();
}

void SvtSelect_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void SvtSelect_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    SvtSelect_SetStateRef(state, &copy, force);
}

void SvtSelect_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void SvtSelect_SetParam(void *state, const SvtSelectParams *svtSelectParams)
{
    if (*svtSelectParams != ((StateOf<SvtSelectParams> *)state)->params) {
        SvtSelectParams *params = &((StateOf<SvtSelectParams> *)state)->params;
        *params = *svtSelectParams;
    }
}

bool SvtSelect_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool SvtSelect_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return SvtSelect_StateRefEquals(state, &copy);
}

struct H {
    SvtSelect *p;

    H(SvtSelect *q) : p(q) {}
};

struct T {
    int flags[2];
    int items[2][2];
};

inline int Level(int r)
{
    if (r == CHARA_SABER && Var_Get(VAR_SABER_CLEAR_LEVEL) > 0)
        return Var_Get(VAR_SABER_CLEAR_LEVEL);
    if (r == CHARA_ARCHER && Var_Get(VAR_ARCHER_CLEAR_LEVEL) > 0)
        return Var_Get(VAR_ARCHER_CLEAR_LEVEL);
    if (r == CHARA_CASTER && Var_Get(VAR_CASTER_CLEAR_LEVEL) > 0)
        return Var_Get(VAR_CASTER_CLEAR_LEVEL);
    if (r == CHARA_GILGAMESH && Var_Get(VAR_GILGAMESH_CLEAR_LEVEL) > 0)
        return Var_Get(VAR_GILGAMESH_CLEAR_LEVEL);
    return 0;
}

void SvtSelect_UpdateClose(void *sArg)
{
    SvtSelect *svtSelect = (SvtSelect *)sArg;
    T t;
    switch (svtSelect->state.phase) {
    case 0:
        int r = -1;
        int *psel = &svtSelect->params.cursor;
        switch (*psel) {
        case 0:
            Layout_PlayMotion(&svtSelect->layout, 9, 1, 0);
            r = 0x11;
            break;
        case 1:
            Layout_PlayMotion(&svtSelect->layout, 10, 1, 0);
            r = 0x12;
            break;
        case 2:
            Layout_PlayMotion(&svtSelect->layout, 11, 1, 0);
            r = 0x13;
            break;
        case 3:
            Layout_PlayMotion(&svtSelect->layout, 12, 1, 0);
            r = 0x14;
            break;
        }
        if (r != -1) {
            g_Save.servantId = r;
            g_Save.servantCostume = 0;
            g_Save.chosenServantId = r;
            g_Save.chosenServantCostume = 0;
            ServantParam_Copy((ServantParam *)g_Save.servantParam, CharaParam_FindIndex(r), g_Save.servantLevel);
            Var_Set(VAR_SERVANT_ID, r);
            int lv = 0;
            if (r == CHARA_SABER && Var_Get(VAR_SABER_CLEAR_LEVEL) > 0)
                lv = Var_Get(VAR_SABER_CLEAR_LEVEL);
            else if (r == CHARA_ARCHER && Var_Get(VAR_ARCHER_CLEAR_LEVEL) > 0)
                lv = Var_Get(VAR_ARCHER_CLEAR_LEVEL);
            else if (r == CHARA_CASTER && Var_Get(VAR_CASTER_CLEAR_LEVEL) > 0)
                lv = Var_Get(VAR_CASTER_CLEAR_LEVEL);
            else if (r == CHARA_GILGAMESH && Var_Get(VAR_GILGAMESH_CLEAR_LEVEL) > 0)
                lv = Var_Get(VAR_GILGAMESH_CLEAR_LEVEL);
            if (lv > 0) {
                g_Save.servantLevel = lv;
                Save_RecalcParams(g_Save.servantLevel);
                g_Save.nextExp = Level_GetNextExp(g_Save.servantLevel);
                Save_FillMasterMp();
                Save_FillServantHpMp();
                g_Save.totalExp = 0;
                for (int i = 1; i < lv; i++)
                    g_Save.totalExp += Level_GetNextExp(i);
            }
            t.flags[0] = 0x7B;
            t.flags[1] = 0x7F;
            t.items[0][0] = 0x190003;
            t.items[0][1] = 0x1A0003;
            t.items[1][0] = 0x190002;
            t.items[1][1] = 0x1A0002;
            for (int i = 0; i < 2; i++) {
                if (Flag_Get(t.flags[i])) {
                    int id = g_Save.playerProfile == 0 ? t.items[i][0] : t.items[i][1];
                    if (id != -1) {
                        ItemParam *it = (ItemParam *)Item_Find(id >> 16, id & 0xFFFF);
                        if (it)
                            Inventory_SetCount(it->category, it->id, 1);
                    }
                }
            }
            SvtSelect_SetPhase((ScreenState *)&svtSelect->state, 1);
        } else {
            SvtSelect_SetState((ScreenState *)&svtSelect->state, SvtSelect_UpdateMain_method, 0);
        }
        break;
    case 1:
        H h(svtSelect);
        int e = Layout_IsMotionStop(&h.p->layout);
        SvtSelect *svtSelect = h.p;
        if (e)
            SvtSelect_SetState((ScreenState *)&svtSelect->state, SvtSelect_Unload_method, 0);
        break;
    }
}
