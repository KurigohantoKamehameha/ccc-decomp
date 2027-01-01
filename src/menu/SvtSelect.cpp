#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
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

#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

extern "C" {
extern REF(const char) g_SvtSelectHelpPart;
extern StateOf<SvtSelectParams> *SvtSelectState_Ctor(StateOf<SvtSelectParams> *s);
extern ScreenStateFunc SvtSelect_NoState_method;
extern const ScreenStateFunc SvtSelect_UpdateOpen_method, SvtSelect_UpdateMain_method, SvtSelect_UpdateClose_method,
    SvtSelect_LoadAssets_method, SvtSelect_Unload_method, SvtSelect_Finish_method;
extern char s_interface_svtselect_msg_bin[UNSIZED], s_interface_svtselect_svt_select_dat[UNSIZED],
    s_interface_svtselect_svt_select_mob[UNSIZED], s_interface_svtselect_svt_select_txb[UNSIZED];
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
        SvtSelectParams *params = &dialog->params;
        const char *text = (const char *)(Chunk_Find(&dialog->text, params->cursor));
        if (text) {
            LayoutColor color = Layout_GetPartColorNamed(&dialog->layout, g_SvtSelectHelpPart);
            Pos2 pos(0.0f, 0.0f);
            Layout_ReadPartPos(&dialog->layout, g_SvtSelectHelpPart, pos);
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
        FileBuf_Dtor((Addr)&select->text, 2);
        SvtSelectState_Dtor(&select->state, 2);
        Layout_Delete(&select->layout, 2);
        Task_Dtor((Task *)select, 0);
        if (flags & 1)
            Mem_Free(select);
    }
}

void SvtSelect_LoadAssets(SvtSelect *select)
{
    int step = select->state.phase;
    switch (step) {
    case 0:
        g_SvtSelectText.data = 0;
        g_SvtSelectText.size = 0;
        if (!LayoutRes_Load(s_interface_svtselect_svt_select_dat, 0x402, (int)1) ||
            !ResTable_Add(s_interface_svtselect_svt_select_mob, 0x400) ||
            !TexBank_Load(s_interface_svtselect_svt_select_txb, 0x296, 0)) {
            SvtSelect_SetState(&select->state, SvtSelect_Unload_method, 0);
        } else {
            if (!LayoutRes_CenterScripts(0x402)) {
                SvtSelect_SetState(&select->state, SvtSelect_Unload_method, 0);
                return;
            }
            SvtSelect_SetPhase(&select->state, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(
                (Addr)s_interface_svtselect_msg_bin, (FileRef *)&g_SvtSelectText.data, (Addr)&g_SvtSelectText.size)) {
            SvtSelect_SetState(&select->state, SvtSelect_Unload_method, 0);
        } else {
            FileRef_Set(
                (PopupDialog *)((AssetBuffer *)&select->text), (Addr)g_SvtSelectText.data, g_SvtSelectText.size);
            SvtSelect_SetState(&select->state, SvtSelect_UpdateOpen_method, 0);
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
            Layout_SetPartNamed(layout, (const char *)AS_POINTER(entry->a), entry->b);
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
    struct SvtSelectParams next;
    next.cursor = select->params.cursor;
    next.finished.v = true;
    SvtSelect_SetParam(&select->state, &next);
}

inline void ChooseServant(int servantId)
{
    g_Save.servantId = servantId;
    g_Save.chosenServantId = servantId;
}

void SvtSelect_UpdateMain(SvtSelect *svtSelect)
{
    switch (svtSelect->state.phase) {
    case 0: {
        int oldCursor = svtSelect->params.cursor;
        SvtSelectParams params;
        params.cursor = oldCursor;
        params.finished.v = svtSelect->params.finished.v;
        int cursor = oldCursor;
        if (MenuInput_IsCirclePressed(3)) {
            switch (cursor) {
            case 0:
                ChooseServant(CHARA_SABER);
                break;
            case 1:
                ChooseServant(CHARA_ARCHER);
                break;
            case 2:
                ChooseServant(CHARA_CASTER);
                break;
            case 3:
                ChooseServant(CHARA_GILGAMESH);
                break;
            }
            Var_Set(VAR_SERVANT_ID, g_Save.servantId);
            PopupDialog_SetNoPause(&svtSelect->dialog, 0);
            PopupDialog_SetLayer(&svtSelect->dialog, 1);
            PopupDialog_SetMode(&svtSelect->dialog, 4);
            svtSelect->dialog.yesSound = 0x2D9;
            int textId = 10;
            if (g_Save.servantId == CHARA_ARCHER && g_Save.playerId == 0) {
                PopupDialog_SetMode(&svtSelect->dialog, 6);
                textId = 11;
            }
            PopupDialog_SetText(&svtSelect->dialog, (const char *)Chunk_Find(&svtSelect->text, textId), 0);
            SvtSelect_SetPhase(&svtSelect->state, 1);
        } else {
#ifdef CCC_PORT
            static const MenuRows rows = {-1000.0f, 1000.0f, 33.0f, 4, {36.0f, 103.0f, 170.0f, 237.0f}};
            MenuPointer_ReportRows(&rows);
#endif
            int result = MenuInput_SelectUpDownWrap((Selection *)&cursor, 3, 0);
            if (result == 2) {
                params.cursor = cursor;
                SvtSelect_SetParam(&svtSelect->state, &params);
                if (oldCursor == 0 && cursor == 1)
                    Layout_PlayMotion(&svtSelect->layout, 1, 1, 0);
                else if (oldCursor == 1 && cursor == 2)
                    Layout_PlayMotion(&svtSelect->layout, 2, 1, 0);
                else if (oldCursor == 2 && cursor == 3)
                    Layout_PlayMotion(&svtSelect->layout, 3, 1, 0);
                else if (oldCursor == 3 && cursor == 0)
                    Layout_PlayMotion(&svtSelect->layout, 4, 1, 0);
            } else if (result == 1) {
                params.cursor = cursor;
                SvtSelect_SetParam(&svtSelect->state, &params);
                if (oldCursor == 0 && cursor == 3)
                    Layout_PlayMotion(&svtSelect->layout, 5, 1, 0);
                else if (oldCursor == 3 && cursor == 2)
                    Layout_PlayMotion(&svtSelect->layout, 6, 1, 0);
                else if (oldCursor == 2 && cursor == 1)
                    Layout_PlayMotion(&svtSelect->layout, 7, 1, 0);
                else if (oldCursor == 1 && cursor == 0)
                    Layout_PlayMotion(&svtSelect->layout, 8, 1, 0);
            }
        }
        break;
    }
    case 1:
        int result = svtSelect->dialog.state;
        if (result == 3) {
            if (svtSelect->dialog.choice == 0)
                SvtSelect_SetState(&svtSelect->state, SvtSelect_UpdateClose_method, 0);
            else
                SvtSelect_SetPhase(&svtSelect->state, 0);
        } else if (result == 0) {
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
StateOf<SvtSelectParams> *SvtSelectState_Ctor(StateOf<SvtSelectParams> *owner)
{
    owner->state.current = SvtSelect_NoState_method;
    owner->state.previous = SvtSelect_NoState_method;
    owner->state.phase = 0;
    owner->params.cursor = 0;
    owner->params.finished = 0;
    return owner;
}
}

void SvtSelectState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void SvtSelect_CallState(const SvtSelect *state, SvtSelect *owner)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)owner), state);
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

void SvtSelect_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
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
    REF(SvtSelect) p;

    H(SvtSelect *q) : p(q) {}
};

struct T {
    int flags[2];
    int items[2][2];
};

void SvtSelect_UpdateClose(SvtSelect *svtSelect)
{
    T rewards;
    switch (svtSelect->state.phase) {
    case 0: {
        int servantId = -1;
        int *cursor = &svtSelect->params.cursor;
        switch (*cursor) {
        case 0:
            Layout_PlayMotion(&svtSelect->layout, 9, 1, 0);
            servantId = CHARA_SABER;
            break;
        case 1:
            Layout_PlayMotion(&svtSelect->layout, 10, 1, 0);
            servantId = CHARA_ARCHER;
            break;
        case 2:
            Layout_PlayMotion(&svtSelect->layout, 11, 1, 0);
            servantId = CHARA_CASTER;
            break;
        case 3:
            Layout_PlayMotion(&svtSelect->layout, 12, 1, 0);
            servantId = CHARA_GILGAMESH;
            break;
        }
        if (servantId != -1) {
            g_Save.servantId = servantId;
            g_Save.servantCostume = 0;
            g_Save.chosenServantId = servantId;
            g_Save.chosenServantCostume = 0;
            ServantParam_Copy(
                (ServantParam *)g_Save.servantParam, CharaParam_FindIndex(servantId), g_Save.servantLevel);
            Var_Set(VAR_SERVANT_ID, servantId);
            int level = 0;
            if (servantId == CHARA_SABER && Var_Get(VAR_SABER_CLEAR_LEVEL) > 0)
                level = Var_Get(VAR_SABER_CLEAR_LEVEL);
            else if (servantId == CHARA_ARCHER && Var_Get(VAR_ARCHER_CLEAR_LEVEL) > 0)
                level = Var_Get(VAR_ARCHER_CLEAR_LEVEL);
            else if (servantId == CHARA_CASTER && Var_Get(VAR_CASTER_CLEAR_LEVEL) > 0)
                level = Var_Get(VAR_CASTER_CLEAR_LEVEL);
            else if (servantId == CHARA_GILGAMESH && Var_Get(VAR_GILGAMESH_CLEAR_LEVEL) > 0)
                level = Var_Get(VAR_GILGAMESH_CLEAR_LEVEL);
            if (level > 0) {
                g_Save.servantLevel = level;
                Save_RecalcParams(g_Save.servantLevel);
                g_Save.nextExp = Level_GetNextExp(g_Save.servantLevel);
                Save_FillMasterMp();
                Save_FillServantHpMp();
                g_Save.totalExp = 0;
                for (int i = 1; i < level; i++)
                    g_Save.totalExp += Level_GetNextExp(i);
            }
            rewards.flags[0] = 0x7B;
            rewards.flags[1] = 0x7F;
            rewards.items[0][0] = 0x190003;
            rewards.items[0][1] = 0x1A0003;
            rewards.items[1][0] = 0x190002;
            rewards.items[1][1] = 0x1A0002;
            for (int i = 0; i < 2; i++) {
                if (Flag_Get(rewards.flags[i])) {
                    int id = g_Save.playerProfile == 0 ? rewards.items[i][0] : rewards.items[i][1];
                    if (id != -1) {
                        ItemParam *item = Item_Find(id >> 16, id & 0xFFFF);
                        if (item)
                            Inventory_SetCount(item->category, item->id, 1);
                    }
                }
            }
            SvtSelect_SetPhase(&svtSelect->state, 1);
        } else {
            SvtSelect_SetState(&svtSelect->state, SvtSelect_UpdateMain_method, 0);
        }
        break;
    }
    case 1:
        H held(svtSelect);
        int isMotionStop = Layout_IsMotionStop(&held.p->layout);
        SvtSelect *svtSelect = held.p;
        if (isMotionStop)
            SvtSelect_SetState(&svtSelect->state, SvtSelect_Unload_method, 0);
        break;
    }
}
