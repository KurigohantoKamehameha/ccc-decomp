#include "game/osioki.h"
#include "game/array_funcs.h"
#include "game/backlog_funcs.h"
#include "game/chunk_funcs.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob_part.h"
#include "game/obj_file_funcs.h"
#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"
#include "game/osioki_paths_funcs.h"
#include "game/osioki_state_funcs.h"
#include "game/pak_funcs.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/state_of.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern int g_OsiokiStages[1];
extern StateOf<OsiokiParams> *OsiokiState_Ctor(StateOf<OsiokiParams> *s);
extern char g_OsiokiPakPath[64];
extern char g_OsiokiDatPath[];
extern char g_OsiokiTxbPath[];
extern struct Vec2 g_OsiokiTextSize;
extern const char *g_OsiokiListFont00Part;
extern const char *g_OsiokiListFont01Part;
extern const char *g_OsiokiListFont02Part;
extern const char *g_OsiokiListFont00Part2;
extern const char *g_OsiokiOsHp01Part;
extern const char *g_OsiokiOsHp02Part;
extern const char *g_OsiokiOsHp03Part;
int printf(const char *, ...);
extern ScreenStateFunc Osioki_NoState_method;
extern const ScreenStateFunc Osioki_UpdateMain_method, Osioki_LoadPack_method, Osioki_LoadAssets_method,
    Osioki_Unload_method, Osioki_UpdateClose_method, Osioki_UpdateOpen_method;
extern const char s_pack_osioki[1], s_pack_osioki_s[1], s_pack_osioki_s_pak[1], s_os_hp_00[1], s_sg_bg[1], s_bg_00[1],
    s_list_add02_01[1], s_list_add02_02[1], s_cursor00[1], s_index_d[1], s_answer[1];
extern char s_sos_s_dat[], s_interface_osioki[], s_sos_s_txb[], s_interface_osioki_msg_bin[1],
    s_effect_field_ef_evt_Punish_efp[1], s_interface_osioki_os_start_dat[1], s_interface_osioki_os_select_dat[1],
    s_interface_osioki_os_cur_dat[1], s_interface_osioki_os_filter_dat[1], s_interface_osioki_os_hp_all_dat[1],
    s_interface_osioki_os_mot_mob[1], s_interface_sg_sg_mot_mob[1], s_interface_osioki_os_select_txb[1];
}

struct T;

bool Osioki_Open(int a)
{
    if (!g_Osioki && Osioki_IsValidStage(a)) {
        T *r = 0;
        T *p = (T *)Mem_New(0x940);
        if (p) {
            Osioki_Ctor(p, a);
            r = p;
        }
        g_Osioki = (Osioki *)r;
        g_OsiokiChoice = -1;
    }
    return g_Osioki != 0;
}

void Osioki_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_Osioki) {
        g_Osioki->done = 1;
        g_Osioki = 0;
    }
}

void Osioki_Start(void)
{
    if (g_Osioki)
        Osioki_StartClose(g_Osioki);
}

int Osioki_IsModeDone(void)
{
    if (g_Osioki)
        return Osioki_GetModeDone(g_Osioki);
    return 0;
}

int Osioki_IsReady(void)
{
    if (g_Osioki == 0)
        return 0;
    return Osioki_IsState(&g_Osioki->state, Osioki_UpdateMain_method);
}

void Osioki_SetMode(int kind, int p1, int p2, int p3)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_StartMode(g_Osioki, kind, p1, p2, p3, p2, p3);
}

int Osioki_IsValidStage(int k)
{
    for (unsigned i = 0; i < 7; i++)
        if (k == g_OsiokiStages[i])
            return 1;
    return 0;
}

int Osioki_IsValidMode(int p0)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 15) == 0) {
        return 0;
    }
    return 1;
}

int Osioki_GetChoice(void)
{
    return g_OsiokiChoice;
}

int Osioki_GetHp(void)
{
    return g_OsiokiHp;
}

void Osioki_StartMotion12(void)
{
    if (g_Osioki)
        Osioki_PlayMotion12(g_Osioki);
}

void Osioki_StartMotion14(void)
{
    if (g_Osioki)
        Osioki_PlayMotion14(g_Osioki);
}

int Osioki_IsMotionDone(void)
{
    if (!(g_Osioki != 0)) {
        return 1;
    }
    int result = Osioki_IsHpMotionDone(g_Osioki);
    return result;
}

void Osioki_Damage(int p0)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_ApplyDamage(g_Osioki, p0, p0);
}

int Osioki_IsDamageDone(void)
{
    if (!(g_Osioki != 0)) {
        return 1;
    }
    int result = Osioki_IsDamageMotionDone(g_Osioki);
    return result;
}

void Osioki_ShowLayouts(bool show)
{
    if (g_Osioki)
        Osioki_ToggleLayoutFlags(g_Osioki, show);
}

void Osioki_PlayEffect(int kind)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_CreateEffect(g_Osioki, kind, kind);
}

void Osioki_EndEffect(void)
{
    if (g_Osioki)
        Osioki_DeleteEffect(g_Osioki);
}

int Osioki_IsBusy(void)
{
    if (g_Osioki == 0) {
        return 0;
    }
    int result = Osioki_GetModeDone((void *)g_Osioki);
    return ((unsigned int)result < 1);
}

void *Osioki_Ctor(void *oArg, int k)
{
    Osioki *osioki = (Osioki *)oArg;
    int i;
    Task_Ctor((Task *)osioki, 0);
    osioki->vtable = Osioki_vtable;
    Layout_Init((Layout *)((char *)&osioki->startLayout));
    Layout_Init((Layout *)((char *)&osioki->selectLayout));
    Layout_Init((Layout *)((char *)&osioki->cursorLayout));
    Layout_Init((Layout *)((char *)&osioki->filterLayout));
    Layout_Init((Layout *)((char *)&osioki->charaLayout));
    Layout_Init((Layout *)((char *)&osioki->sgLayout));
    Layout_Init((Layout *)((char *)&osioki->hpLayout));
    FileBuf_Ctor((FileRef *)((char *)&osioki->text));
    OsiokiState_Ctor((StateOf<OsiokiParams> *)((char *)&osioki->state));
    osioki->mode = -1;
    osioki->modeStep = 0;
    osioki->charaId = k;
    osioki->offset.x = 0.0f;
    osioki->offset.y = 0.0f;
    osioki->f340 = 0;
    osioki->hpAnim = -1;
    osioki->hp = 3;
    osioki->damage = 0;
    __vec_new(((char *)&osioki->hearts), 3, 0x1F0, OsiokiPaths_Ctor);
    osioki->effectPack = 0;
    osioki->f924 = 6;
    osioki->f928 = 6;
    osioki->effect = 0;
    osioki->openedEffects = 0;
    Task_AddChild(g_RootTask, (Task *)osioki);
    Task_SetPriority((Task *)osioki, 7);
    Osioki_SetState((ScreenState *)((char *)&osioki->state), Osioki_LoadPack_method, 0);
    g_OsiokiHp = osioki->hp;
    return osioki;
}

void Osioki_Dtor(Osioki *osioki, int f)
{
    if (osioki) {
        osioki->vtable = (void *)Osioki_vtable;
        OsiokiState_Dtor(((char *)&osioki->state), 2);
        FileBuf_Dtor((int)((char *)&osioki->text), 2);
        Layout_Delete(&osioki->hpLayout, 2);
        Layout_Delete(&osioki->sgLayout, 2);
        Layout_Delete(&osioki->charaLayout, 2);
        Layout_Delete(&osioki->filterLayout, 2);
        Layout_Delete(&osioki->cursorLayout, 2);
        Layout_Delete(&osioki->selectLayout, 2);
        Layout_Delete(&osioki->startLayout, 2);
        Task_Dtor((Task *)osioki, 0);
        if (f & 1)
            Mem_Free(osioki);
    }
}

void Osioki_LoadPack(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        Pak_Request(s_pack_osioki, 0, -1, 0, 0);
        Pak_Request(Osioki_MakePakPath(osioki, osioki->charaId, 0), 0, -1, 0, 0);
        Osioki_SetPhase(&osioki->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Osioki_SetState(&osioki->state, Osioki_LoadAssets_method, 0);
        break;
    }
}

void Osioki_UpdateMain(Osioki *menu)
{
    switch (menu->mode) {
    case 0:
        Osioki_UpdateMode0((Osioki *)menu);
        return;
    case 1:
        Osioki_UpdateMode1((Osioki *)menu);
        return;
    case 2:
        Osioki_UpdateMode2((Osioki *)menu);
        return;
    case 3:
        Osioki_UpdateMode3((Osioki *)menu);
        return;
    case 4:
        Osioki_UpdateMode4(menu);
        return;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        Osioki_UpdateChoice(menu);
        return;
    case 9:
        Osioki_UpdateMode9((Osioki *)menu);
        return;
    case 10:
        Osioki_UpdateMode10((Osioki *)menu);
        return;
    case 11:
        Osioki_UpdateMode11(menu);
        return;
    case 12:
        Osioki_UpdateMode12((Osioki *)menu);
        break;
    }
}

void Osioki_UpdateClose(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        if (osioki->effect)
            Effect_RequestEnd((Effect *)osioki->effect);
        Osioki_SetPhase(&osioki->state, 1);
        break;
    case 1:
        if (osioki->effect) {
            if (!EffectSystem_IsAlive((int)osioki->effect)) {
                osioki->effect = 0;
                Osioki_SetState(&osioki->state, Osioki_Unload_method, 0);
            }
        } else {
            Osioki_SetState(&osioki->state, Osioki_Unload_method, 0);
        }
        break;
    }
}

extern const ScreenStateFunc Osioki_ReleasePack_method;

void Osioki_Unload(Osioki *screen)

{
    Layout_Release((Layout *)(void *)((char *)&screen->startLayout));
    Layout_Release((Layout *)(void *)((char *)&screen->cursorLayout));
    Layout_Release((Layout *)(void *)((char *)&screen->selectLayout));
    Layout_Release((Layout *)(void *)((char *)&screen->filterLayout));
    Layout_Release((Layout *)(void *)((char *)&screen->charaLayout));
    Layout_Release((Layout *)(void *)((char *)&screen->sgLayout));
    Layout_Release((Layout *)(void *)((char *)&screen->hpLayout));
    if (screen->effectPack) {
        EffectSystem_RemovePack((int)screen->effectPack);
        File_Free(screen->effectPack);
        screen->effectPack = 0;
    }
    if (screen->openedEffects)
        EffectSystem_Close();
    Sound_FreeBank(g_Sound, 0xe);
    FileBuf_Release((FileBuffer *)(void *)((char *)&screen->text));
    FileRef_Free((FileRef *)((int *)&g_OsiokiText));
    TexBank_Free(0x265);
    TexBank_Free(0x295);
    TexBank_Free(0x294);
    ResTable_Remove(0x42c);
    ResTable_Remove(0x433);
    LayoutRes_Unload(0x42c);
    LayoutRes_Unload(0x436);
    LayoutRes_Unload(0x437);
    LayoutRes_Unload(0x435);
    LayoutRes_Unload(0x434);
    LayoutRes_Unload(0x433);
    LayoutRes_Unload(0x432);
    ((int *)&g_OsiokiText)[0] = 0;
    ((int *)&g_OsiokiText)[1] = 0;
    Osioki_SetState((ScreenState *)(void *)((char *)&screen->state), Osioki_ReleasePack_method, '\0');
}

extern const ScreenStateFunc Osioki_Finish_method;
extern char s_pack_osioki_pak[1];

void Osioki_ReleasePack(Osioki *osioki)
{
    unsigned int uVar1;
    int iVar2;

    Pak_Release((int)s_pack_osioki_pak);
    uVar1 = (unsigned int)Osioki_MakePakPath(osioki, osioki->charaId, 1);
    iVar2 = (int)ObjFile_FindEntry((const char *)uVar1);
    if (iVar2 != 0) {
        Pak_Release(uVar1);
    }
    Osioki_SetState(&osioki->state, Osioki_Finish_method, 0);
    return;
}

void Osioki_Finish(int a, int b, int c, int d)
{
    Osioki_Close(a, b, c, d);
}

void Osioki_UpdateMode0(Osioki *screen)
{
    if (*(int *)((char *)screen + 0x340) == 0) {
        struct {
            OsiokiParams next;
            Osioki *owner;
        } local;

        Osioki *owner;
        local.owner = screen;
        int ready = Layout_IsMotionStop((Layout *)((char *)screen + 0x50));
        owner = local.owner;
        if (ready) {
            local.owner = owner;
            ready = Layout_IsMotionStop((Layout *)((char *)owner + 0x230));
            owner = local.owner;
            if (ready) {
                int second = owner->params.cursorState;
                local.next.cursor = owner->params.cursor;
                unsigned char kind = owner->params.f9;
                local.next.cursorState = second;
                local.next.f9 = kind;
                local.next.ready = 1;
                Osioki_SetParam(&owner->state, &local.next);
            }
        }
    }
}

void Osioki_UpdateMode1(Osioki *screen)
{
    struct {
        OsiokiParams next;
        Osioki *owner;
    } local;

    local.owner = screen;
    int ready = Layout_IsMotionStop(&screen->sgLayout);
    Osioki *owner = local.owner;
    if (ready) {
        int second = owner->params.cursorState;
        int first = owner->params.cursor;
        local.next.cursor = first;
        unsigned char kind = owner->params.f9;
        local.next.cursorState = second;
        local.next.f9 = kind;
        local.next.ready = 1;
        Osioki_SetParam(&owner->state, &local.next);
    }
}

void Osioki_UpdateMode2(Osioki *screen)
{
    struct {
        OsiokiParams next;
        Osioki *owner;
    } local;

    local.owner = screen;
    int ready = Layout_IsMotionStop(&screen->sgLayout);
    Osioki *owner = local.owner;
    if (ready) {
        int second = owner->params.cursorState;
        int first = owner->params.cursor;
        local.next.cursor = first;
        unsigned char kind = owner->params.f9;
        local.next.cursorState = second;
        local.next.f9 = kind;
        local.next.ready = 1;
        Osioki_SetParam(&owner->state, &local.next);
    }
}

void Osioki_UpdateMode3(Osioki *screen)
{
    struct {
        OsiokiParams next;
        Osioki *owner;
    } local;

    local.owner = screen;
    int ready = Layout_IsMotionStop(&screen->sgLayout);
    Osioki *owner = local.owner;
    if (ready) {
        int second = owner->params.cursorState;
        int first = owner->params.cursor;
        local.next.cursor = first;
        unsigned char kind = owner->params.f9;
        local.next.cursorState = second;
        local.next.f9 = kind;
        local.next.ready = 1;
        Osioki_SetParam(&owner->state, &local.next);
    }
}

void Osioki_UpdateMode4(Osioki *screen)
{
    Osioki_UpdateOneChoice((Osioki *)screen);
}

void Osioki_UpdateChoice(Osioki *osioki)
{
    if (osioki->modeStep == 0) {
        Osioki_UpdateTwoChoices((Osioki *)osioki);
        return;
    }
    Osioki_UpdateOneChoice((Osioki *)osioki);
}

void Osioki_UpdateMode9(Osioki *screen)
{
    struct {
        OsiokiParams next;
        Osioki *owner;
    } local;

    local.owner = screen;
    int ready = Layout_IsMotionStop(&screen->charaLayout);
    Osioki *owner = local.owner;
    if (ready) {
        int second = owner->params.cursorState;
        int first = owner->params.cursor;
        local.next.cursor = first;
        unsigned char kind = owner->params.f9;
        local.next.cursorState = second;
        local.next.f9 = kind;
        local.next.ready = 1;
        Osioki_SetParam(&owner->state, &local.next);
    }
}

void Osioki_UpdateMode10(Osioki *screen)
{
    struct {
        OsiokiParams next;
        Osioki *owner;
    } local;

    local.owner = screen;
    int ready = Layout_IsMotionStop(&screen->charaLayout);
    Osioki *owner = local.owner;
    if (ready) {
        int second = owner->params.cursorState;
        int first = owner->params.cursor;
        local.next.cursor = first;
        unsigned char kind = owner->params.f9;
        local.next.cursorState = second;
        local.next.f9 = kind;
        local.next.ready = 1;
        Osioki_SetParam(&owner->state, &local.next);
    }
}

void Osioki_UpdateMode11(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        if (Layout_IsMotionStop(&osioki->charaLayout)) {
            OsiokiParams r;
            r.cursor = osioki->params.cursor;
            r.f9 = osioki->params.f9;
            r.ready = 1;
            r.cursorState = 10;
            void *seq = ((char *)&osioki->state);
            Osioki_SetParam(seq, &r);
            Osioki_SetPhase((ScreenState *)seq, 1);
        }
        break;
    case 1:
        if (MenuInput_IsCirclePressed(-1)) {
            OsiokiParams r;
            r.cursor = osioki->params.cursor;
            r.cursorState = osioki->params.cursorState;
            r.f9 = osioki->params.f9;
            OsiokiParams *rPtr = &r;
            void *seq = 0;
            r.ready = 1;
            seq = ((char *)&osioki->state);
            Osioki_SetParam(seq, rPtr);
            Osioki_SetPhase((ScreenState *)seq, 3);
        }
        break;
    }
}

void Osioki_UpdateMode12(Osioki *screen)
{
    struct {
        OsiokiParams next;
        Osioki *owner;
    } local;

    local.owner = screen;
    int ready = Layout_IsMotionStop(&screen->charaLayout);
    Osioki *owner = local.owner;
    if (ready) {
        int second = owner->params.cursorState;
        int first = owner->params.cursor;
        local.next.cursor = first;
        unsigned char kind = owner->params.f9;
        local.next.cursorState = second;
        local.next.f9 = kind;
        local.next.ready = 1;
        Osioki_SetParam(&owner->state, &local.next);
    }
}

void Osioki_UpdateOneChoice(Osioki *screen)
{
    struct {
        OsiokiParams selection;
        Layout *volatile front;
    } local;

    switch (screen->state.phase) {
    case 0: {
        if (!Layout_IsMotionStop(&screen->filterLayout)) {
            break;
        }
        Layout *front = &screen->selectLayout;
        local.front = front;
        int ready = Layout_IsMotionStop(front);
        front = local.front;
        if (!ready) {
            break;
        }
        Layout_TryPlayMotion(front, 0, 0, 0);
        Layout_TryPlayMotion(&screen->cursorLayout, 10, 0, 0);
        Osioki_SetPhase(&screen->state, 1);
        break;
    }
    case 1: {
        if (!MenuInput_IsCirclePressed(0x223)) {
            break;
        }
        Layout_PlayMotion(&screen->selectLayout, 4, 0, 0);
        g_OsiokiChoice = 0;
        Osioki_SetPhase(&screen->state, 2);
        Osioki_PlayEffect(screen->f924);
        break;
    }
    case 2: {
        Layout *front = &screen->selectLayout;
        local.front = front;
        int ready = Layout_IsMotionStop(front);
        front = local.front;
        if (!ready) {
            break;
        }
        Layout_SetFlags(front, g_LayoutHidden);
        Osioki_ToggleLayoutFlags((Osioki *)screen, 0);
        local.selection.cursor = screen->params.cursor;
        local.selection.cursorState = screen->params.cursorState;
        local.selection.f9 = screen->params.f9;
        local.selection.ready = 1;
        ScreenState *state = &screen->state;
        Osioki_SetParam(state, &local.selection);
        Osioki_SetPhase(state, 3);
        break;
    }
    }
}

void Osioki_StartClose(Osioki *osioki)
{
    int result = Osioki_GetModeDone(osioki);
    if (result == 0) {
        return;
    }
    Osioki_SetState(&osioki->state, Osioki_UpdateClose_method, 0);
}

int Osioki_GetModeDone(void *osioki)
{
    volatile unsigned char ready = ((Osioki *)osioki)->params.ready;
    return ready;
}

void Osioki_ShowOneChoice(Osioki *osioki)
{
    Layout_ClearFlags((Layout *)((char *)&osioki->filterLayout), g_LayoutHidden);
    Layout_ClearFlags((Layout *)((char *)&osioki->selectLayout), g_LayoutHidden);
    Layout_ClearFlags((Layout *)((char *)&osioki->cursorLayout), g_LayoutHidden);
    Layout_PlayMotion((Layout *)((char *)&osioki->filterLayout), 0xB, 0, 0);
    Layout_PlayMotion((Layout *)((char *)&osioki->selectLayout), 2, 0, 0);
}

void Osioki_ShowTwoChoices(Osioki *osioki)
{
    Layout_ClearFlags((Layout *)((char *)&osioki->filterLayout), g_LayoutHidden);
    Layout_ClearFlags((Layout *)((char *)&osioki->selectLayout), g_LayoutHidden);
    Layout_ClearFlags((Layout *)((char *)&osioki->cursorLayout), g_LayoutHidden);
    Layout_PlayMotion((Layout *)((char *)&osioki->filterLayout), 0xB, 0, 0);
    Layout_PlayMotion((Layout *)((char *)&osioki->selectLayout), 3, 0, 0);
}

void Osioki_PlayMotion12(Osioki *osioki)
{
    Layout_ClearFlags((Layout *)((char *)&osioki->hpLayout), g_LayoutHidden);
    Layout_PlayMotion((Layout *)((char *)&osioki->hpLayout), 0xC, 1, 0);
}

void Osioki_PlayMotion14(Osioki *osioki)
{
    Layout_PlayMotion((Layout *)((char *)&osioki->hpLayout), 0xE, 1, 0);
}

int Osioki_IsHpMotionDone(Osioki *osioki)
{
    return Layout_IsMotionStop(&osioki->hpLayout);
}

void Osioki_ApplyDamage(Osioki *osioki, int n, int arg2)
{
    if (osioki->hp > 0) {
        int left = osioki->hp - n;
        osioki->hpAnim = 0;
        if (left < 0) {
            osioki->hp = 0;
            osioki->damage = left + n;
        } else {
            osioki->hp = left;
            osioki->damage = n;
        }
        g_OsiokiHp = osioki->hp;
        Layout_PlayMotion(&osioki->hpLayout, 13, 1, 0);
    }
}

int Osioki_IsDamageMotionDone(Osioki *osioki)
{
    return Layout_IsMotionStop(&osioki->hpLayout);
}

void Osioki_ToggleLayoutFlags(Osioki *osioki, bool show)
{
    if (show) {
        Layout_ClearFlags(&osioki->filterLayout, g_LayoutHidden);
        return;
    }
    Layout_SetFlags(&osioki->filterLayout, g_LayoutHidden);
}

void Osioki_CreateEffect(Osioki *osioki, int kind, int arg2)
{
    int id = -1;
    Effect *effect;
    switch (kind) {
    case 0:
        id = 0x2032172;
        break;
    case 1:
        id = 0x20322B2;
        break;
    case 2:
        id = 0x2032173;
        break;
    case 3:
        id = 0x20322B3;
        break;
    case 4:
        id = 0x2032177;
        break;
    case 5:
        break;
    }
    if (id != -1) {
        Osioki_DeleteEffect(osioki);
        effect = EffectSystem_Create(id, 1);
        if (effect) {
            effect->flags |= 0x4000;
            if (id == 4)
                osioki->effect = effect;
        }
    }
}

void Osioki_DeleteEffect(Osioki *osioki)
{
    Osioki *p0 = osioki;
    if (p0->effect == 0) {
        return;
    }
    Effect_RequestEnd((Effect *)p0->effect);
    p0->effect = 0;
}

char *Osioki_MakePakPath(Osioki *osioki, int unused, unsigned char alternate)
{
    const char *name = Osioki_GetCharaCode(osioki, osioki->charaId);
    char *buf;
    if (!name)
        return 0;
    buf = g_OsiokiPakPath;
    memset(buf, 0, 64);
    if (alternate == 0)
        sprintf(buf, s_pack_osioki_s, name);
    else
        sprintf(buf, s_pack_osioki_s_pak, name);
    return buf;
}

void *Osioki_MakeDatPath(Osioki *osioki, int arg1)
{
    int result = (int)Osioki_GetCharaCode(osioki, osioki->charaId);
    if (result == 0) {
        return 0;
    }
    memset((&g_OsiokiDatPath), 0, 0x40);
    sprintf((char *)(&g_OsiokiDatPath), (const char *)(&s_sos_s_dat), (&s_interface_osioki), result);
    return (&g_OsiokiDatPath);
}

void *Osioki_MakeTxbPath(Osioki *osioki, int arg1)
{
    int result = (int)Osioki_GetCharaCode(osioki, osioki->charaId);
    if (result == 0) {
        return 0;
    }
    memset((&g_OsiokiTxbPath), 0, 0x40);
    sprintf((char *)(&g_OsiokiTxbPath), (const char *)(&s_sos_s_txb), (&s_interface_osioki), result);
    return (&g_OsiokiTxbPath);
}

const char *Osioki_GetCharaCode(Osioki *osioki, int arg1)
{
    return SgEntry_GetCharaCode((int)(*(void **)&osioki->charaId));
}

struct __attribute__((aligned(16))) VZ : Vec2WA {
    VZ()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

void Osioki_Draw(Osioki *osioki)
{
    OsiokiParams prev(g_Osioki->params);
    if (Osioki_IsState(&osioki->state, Osioki_UpdateOpen_method) ||
        Osioki_IsState(&osioki->state, Osioki_UpdateMain_method) ||
        Osioki_IsState(&osioki->state, Osioki_UpdateClose_method)) {
        OsiokiParams cur(osioki->params);
        int which = cur.cursor;
        Layout_Draw(&osioki->sgLayout);
        Layout_Draw(&osioki->charaLayout);
        Layout_Draw(&osioki->filterLayout);
        Layout *layout = &osioki->selectLayout;
        Layout_ShowPartNamed(layout, s_list_add02_01, which == 0);
        Layout_ShowPartNamed(layout, s_list_add02_02, which == 1);
        Layout_Draw(layout);
        if (!Layout_HasFlags(layout, g_LayoutHidden)) {
            if (osioki->mode == 4) {
                VZ p;
                Layout_GetPartPos(layout, Layout_FindPart(layout, g_OsiokiListFont00Part), (Vec2 *)&p);
                p.y += g_LayoutTextScale.y * 0.5f;
                LayoutColor c = Layout_GetPartColorNamed(layout, g_OsiokiListFont00Part);
                int id = osioki->charaId * 13;
                const char *t = (const char *)Chunk_Find(((char *)&osioki->text), id);
                if (t)
                    Layout_DrawText(
                        layout, (const Vec2 *)&p, (const Vec2 *)((Vec2WA *)&g_LayoutTextScale), t, c.word, 0, 3);
            } else if (osioki->mode == 5 || osioki->mode == 6 || osioki->mode == 7 || osioki->mode == 8 ||
                       osioki->mode == 13 || osioki->mode == 14) {
                if (osioki->modeStep == 0) {
                    int a = 1, b = 2;
                    if (osioki->mode == 6) {
                        a = 3;
                        b = 4;
                    } else if (osioki->mode == 7) {
                        a = 5;
                        b = 6;
                    } else if (osioki->mode == 8) {
                        a = 7;
                        b = 8;
                    } else if (osioki->mode == 13) {
                        a = 9;
                        b = 10;
                    } else if (osioki->mode == 14) {
                        a = 11;
                        b = 12;
                    }
                    VZ p;
                    Layout_GetPartPos(layout, Layout_FindPart(layout, g_OsiokiListFont01Part), (Vec2 *)&p);
                    p.y += g_LayoutTextScale.y * 0.5f;
                    LayoutColor c = Layout_GetPartColorNamed(layout, g_OsiokiListFont01Part);
                    if (which == 0) {
                        c.rgba[0] = 0x4C;
                        c.rgba[1] = 6;
                        c.rgba[2] = 6;
                    }
                    const char *t = (const char *)Chunk_Find(((char *)&osioki->text), osioki->charaId * 13 + a);
                    if (t)
                        Layout_DrawText(
                            layout, (const Vec2 *)&p, (const Vec2 *)((Vec2WA *)&g_LayoutTextScale), t, c.word, 0, 3);
                    {
                        VZ p;
                        Layout_GetPartPos(layout, Layout_FindPart(layout, g_OsiokiListFont02Part), (Vec2 *)&p);
                        p.y += g_LayoutTextScale.y * 0.5f;
                        LayoutColor c = Layout_GetPartColorNamed(layout, g_OsiokiListFont02Part);
                        if (which == 1) {
                            c.rgba[0] = 0x4C;
                            c.rgba[1] = 6;
                            c.rgba[2] = 6;
                        }
                        const char *t = (const char *)Chunk_Find(((char *)&osioki->text), osioki->charaId * 13 + b);
                        if (t)
                            Layout_DrawText(layout, (const Vec2 *)&p, (const Vec2 *)((Vec2WA *)&g_LayoutTextScale), t,
                                c.word, 0, 3);
                    }
                } else {
                    VZ p;
                    Layout_GetPartPos(layout, Layout_FindPart(layout, g_OsiokiListFont00Part2), (Vec2 *)&p);
                    p.y += g_LayoutTextScale.y * 0.5f;
                    LayoutColor c = Layout_GetPartColorNamed(layout, g_OsiokiListFont00Part2);
                    int k = 1;
                    if (osioki->mode == 6)
                        k = 3;
                    else if (osioki->mode == 7)
                        k = 5;
                    else if (osioki->mode == 8)
                        k = 7;
                    else if (osioki->mode == 13)
                        k = 9;
                    else if (osioki->mode == 14)
                        k = 11;
                    const char *t = (const char *)Chunk_Find(((char *)&osioki->text), osioki->charaId * 13 + k);
                    if (t)
                        Layout_DrawText(
                            layout, (const Vec2 *)&p, (const Vec2 *)((Vec2WA *)&g_LayoutTextScale), t, c.word, 0, 3);
                }
            }
            LayoutColor cc = Layout_GetPartColorNamed(layout, s_cursor00);
            int n = osioki->cursorLayout.partCount;
            for (int i = 0; i < n; i++)
                Layout_SetPartColor(&osioki->cursorLayout, i, cc);
            *(Vec2WA *)&osioki->cursorLayout.pos = osioki->offset;
            Layout_Draw(&osioki->cursorLayout);
        }
        Layout_Draw(&osioki->hpLayout);
        Layout_Draw(&osioki->startLayout);
    }
}

void Osioki_LoadAssets(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        g_OsiokiText.data = 0;
        g_OsiokiText.size = 0;
        if (!LayoutRes_Load(s_interface_osioki_os_start_dat, 0x432, (int)1) ||
            !LayoutRes_Load(s_interface_osioki_os_select_dat, 0x433, (int)1) ||
            !LayoutRes_Load(s_interface_osioki_os_cur_dat, 0x434, (int)1) ||
            !LayoutRes_Load(s_interface_osioki_os_filter_dat, 0x435, (int)1) ||
            !LayoutRes_Load(s_interface_osioki_os_hp_all_dat, 0x437, (int)1) ||
            !LayoutRes_Load((const char *)Osioki_MakeDatPath(osioki, osioki->charaId), 0x436, (int)1) ||
            !LayoutRes_Load((const char *)Sg_MakeDatPath(osioki, osioki->charaId), 0x42C, (int)1) ||
            !ResTable_Add(s_interface_osioki_os_mot_mob, 0x433) || !ResTable_Add(s_interface_sg_sg_mot_mob, 0x42C) ||
            !TexBank_Load(s_interface_osioki_os_select_txb, 0x294, 0) ||
            !TexBank_Load((char *)Osioki_MakeTxbPath(osioki, osioki->charaId), 0x295, 0) ||
            !TexBank_Load((char *)Sg_MakeTxbPath(osioki, osioki->charaId), 0x265, 0)) {
            Osioki_SetState(&osioki->state, Osioki_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x432) || !LayoutRes_CenterScripts(0x433) || !LayoutRes_CenterScripts(0x434) ||
            !LayoutRes_CenterScripts(0x435) || !LayoutRes_CenterScripts(0x437) || !LayoutRes_CenterScripts(0x436) ||
            !LayoutRes_CenterScripts(0x42C)) {
            Osioki_SetState(&osioki->state, Osioki_Unload_method, 0);
            return;
        }
        Osioki_SetPhase(&osioki->state, 1);
        break;
    case 1:
        FileRef_Load((int)s_interface_osioki_msg_bin, (FileRef *)&g_OsiokiText.data, (int)&g_OsiokiText.size);
        FileRef_Set((PopupDialog *)&osioki->text, (int)g_OsiokiText.data, g_OsiokiText.size);
        Sound_LoadBank(g_Sound, 14);
        osioki->effectPack = File_Load(s_effect_field_ef_evt_Punish_efp, 0, 0, -1, 0, 0);
        EffectSystem_AddPack((int)osioki->effectPack, 1, 0);
        if (!EffectSystem_IsOpen()) {
            EffectSystem_Open();
            osioki->openedEffects = 1;
        }
        Osioki_SetState(&osioki->state, Osioki_UpdateOpen_method, 0);
        break;
    }
}

void Osioki_UpdateOpen(Osioki *osioki)
{
    OsiokiParams info = osioki->params;
    switch (osioki->state.phase) {
    case 0:
        Layout_Setup(&osioki->startLayout, 0x432, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->selectLayout, 0x433, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->cursorLayout, 0x434, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->filterLayout, 0x435, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->charaLayout, 0x436, 0x433, 0x295, 0, 1);
        Layout_Setup(&osioki->sgLayout, 0x42C, 0x42C, 0x265, 0, 1);
        Layout_Setup(&osioki->hpLayout, 0x437, 0x433, 0x294, 0, 1);
        Layout_ShowPartNamed(&osioki->hpLayout, s_os_hp_00, 0);
        PartId a[1] = {{s_sg_bg, 0x134000C}};
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(&osioki->charaLayout, a[i].name, a[i].id);
        PartId b[1] = {{s_bg_00, 0x134000C}};
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(&osioki->filterLayout, b[i].name, b[i].id);
        Layout_SetFlags(&osioki->startLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->charaLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->hpLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(&osioki->filterLayout, 11, 0, 0);
        Layout_PlayMotion(&osioki->sgLayout, 5, 0, 0);
        Osioki_SetPhase(&osioki->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&osioki->sgLayout))
            Osioki_SetState(&osioki->state, Osioki_UpdateMain_method, 0);
        break;
    }
}

struct ChoiceParams {
    int cursor;
    int cursorState;
    unsigned char ready;
    unsigned char f9;
};

struct FinishedChoice {
    ChoiceParams params;

    explicit FinishedChoice(const OsiokiParams &o)
    {
        params.cursor = o.cursor;
        params.cursorState = o.cursorState;
        params.f9 = o.f9;
    }
};

void Osioki_UpdateTwoChoices(Osioki *screen)
{
    switch (screen->state.phase) {
    case 0: {
        if (!Layout_IsMotionStop(&screen->filterLayout)) {
            break;
        }
        if (!Layout_IsMotionStop(&screen->selectLayout)) {
            break;
        }
        Layout_TryPlayMotion(&screen->cursorLayout, 10, 0, 0);
        Layout_TryPlayMotion(&screen->selectLayout, 1, 0, 0);
        Osioki_SetPhase(&screen->state, 1);
        break;
    }
    case 1: {
        if (MenuInput_IsCirclePressed(0x223)) {
            Layout_PlayMotion(&screen->selectLayout, 5, 0, 0);
            OsiokiParams *value = &screen->params;
            g_OsiokiChoice = value->cursor;
            Osioki_SetPhase(&screen->state, 2);
            switch (value->cursor) {
            case 0:
                Osioki_PlayEffect(screen->f924);
                break;
            case 1:
                Osioki_PlayEffect((int)screen->f928);
                break;
            }
        } else {
            OsiokiParams value;
            value.cursor = screen->params.cursor;
            value.cursorState = screen->params.cursorState;
            value.ready = screen->params.ready;
            value.f9 = screen->params.f9;
            if (MenuInput_SelectUpDownWrap((Selection *)&value, 1, 0)) {
                Osioki_SetParam(&screen->state, &value);
            }
        }
        break;
    }
    case 2: {
        if (!Layout_IsMotionStop(&screen->selectLayout)) {
            break;
        }
        Layout_SetFlags(&screen->selectLayout, g_LayoutHidden);
        Osioki_ToggleLayoutFlags((Osioki *)screen, 0);
        FinishedChoice next(screen->params);
        next.params.ready = 1;
        ScreenState *state = &screen->state;
        Osioki_SetParam(state, (const OsiokiParams *)&next.params);
        Osioki_SetPhase(state, 3);
        break;
    }
    }
}

void Osioki_StartMode(Osioki *osioki, int kind, int modeStep, int b, int c, int arg5, int arg6)
{
    if (!Osioki_IsValidMode(kind))
        return;
    OsiokiParams info = osioki->params;
    if (!info.ready)
        return;
    info.cursor = 0;
    info.ready = 0;
    char *seq = ((char *)&osioki->state);
    Osioki_SetParam(seq, &info);
    Osioki_SetPhase((ScreenState *)seq, 0);
    osioki->mode = kind;
    osioki->modeStep = modeStep;
    osioki->f340 = 0;
    osioki->f924 = b;
    osioki->f928 = c;
    switch (kind) {
    case 0: {
        Layout *layout = (Layout *)((char *)&osioki->startLayout);
        Layout_ClearFlags(layout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(layout, 15, 0, 0);
        Layout_ShowPartNamed(&osioki->selectLayout, s_bg_00, 0);
        Layout_PlayMotion(&osioki->sgLayout, 5, 0, 0);
        Se_Play(0x224);
        Osioki_PlayMotion12(osioki);
        break;
    }
    case 1:
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(&osioki->sgLayout, 2, 0, 0);
        break;
    case 2:
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(&osioki->sgLayout, 3, 0, 0);
        break;
    case 3:
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(&osioki->sgLayout, 4, 0, 0);
        break;
    case 4:
        Osioki_ShowOneChoice(osioki);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        if (osioki->modeStep == 0)
            Osioki_ShowTwoChoices(osioki);
        else
            Osioki_ShowOneChoice(osioki);
        break;
    case 9: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *layout = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(layout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(layout, 7, 0, 0);
        break;
    }
    case 10: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *layout = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(layout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(layout, 8, 0, 0);
        break;
    }
    case 11: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *layout = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(layout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(layout, 16, 0, 0);
        break;
    }
    case 12: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *layout = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(layout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(layout, 9, 0, 0);
        break;
    }
    }
}

void Osioki_StaticInit(void)
{
    g_OsiokiText.data = 0;
    g_OsiokiText.size = 0;
    g_OsiokiTextSize.x = g_DefaultTextSize;
    g_OsiokiTextSize.y = g_DefaultTextSize;
}

extern "C" {
StateOf<OsiokiParams> *OsiokiState_Ctor(StateOf<OsiokiParams> *s)
{
    s->state.current = Osioki_NoState_method;
    s->state.previous = Osioki_NoState_method;
    s->state.phase = 0;
    s->params.cursor = 0;
    s->params.cursorState = 0;
    s->params.ready = 1;
    return s;
}
}

void OsiokiState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

typedef void (Osioki::*Fn)();

void Osioki_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((Osioki *)o)->**((const Fn *)f))();
}

void Osioki_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void Osioki_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Osioki_SetStateRef(state, &copy, force);
}

void Osioki_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

struct Msg {
    int a;
    int b;
    unsigned char c;
};

inline bool operator==(const Msg &x, const Msg &y)
{
    return x.a == y.a && x.b == y.b && x.c == y.c;
}

struct S {
    char pad[0x14];
    Msg m;
};

inline bool operator!=(const Msg &x, const Msg &y)
{
    return !(x == y);
}

void Osioki_SetParam(void *state, const OsiokiParams *params)
{
    if (*((const Msg *)params) != ((S *)state)->m)
        ((S *)state)->m = *((const Msg *)params);
}

bool Osioki_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool Osioki_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Osioki_StateRefEquals(state, &copy);
}

void *OsiokiPaths_Ctor(void *p0Arg)
{
    OsiokiHeart *p0 = (OsiokiHeart *)p0Arg;
    p0->used = 0;
    p0->done = 0;
    memset(p0, 0, 0x1E0);
    return p0;
}

struct Key {
    float a, b, c, d, e;
    int f, g, h;
};

inline void Apply(void *h, OsiokiHeart *slot, const char *&name)
{
    if (slot->used) {
        MobPart *part = (MobPart *)LayoutMob_GetPartNamed((Mob *)h, name);
        if (part) {
            slot->part.flags &= ~4;
            (*(Key *)&slot->part.x) = (*(Key *)&part->x);
            (*(Key *)&slot->part.y) = (*(Key *)&part->y);
            (*(Key *)&slot->part.z) = (*(Key *)&part->z);
            (*(Vec4 *)&slot->part.mtx[12]) = (*(Vec4 *)&part->mtx[12]);
            LayoutMob_SetPartNamed((Mob *)h, name, (const MobPart *)slot);
        }
    }
}

void Osioki_Update(Osioki *osioki)
{
    if (!Backlog_IsOpen())
        Osioki_CallState(&osioki->state, osioki);
    Layout_Update((Layout *)&osioki->sgLayout);
    Layout_Update((Layout *)&osioki->charaLayout);
    Layout_Update((Layout *)&osioki->filterLayout);
    Layout_Update((Layout *)&osioki->selectLayout);
    Layout_Update((Layout *)&osioki->cursorLayout);
    Layout_Update((Layout *)&osioki->startLayout);
    Layout_Update((Layout *)&osioki->hpLayout);
    if (osioki->hpAnim == 0) {
        void *h = Layout_GetMob((Layout *)&osioki->hpLayout);
        if (h) {
            MobPart *part = (MobPart *)LayoutMob_GetPartNamed((Mob *)h, s_os_hp_00);
            if (part) {
                int n = 0;
                unsigned int i = 0;
                while (n < osioki->damage) {
                    if (!osioki->hearts[i].done) {
                        if (!osioki->hearts[i].used)
                            printf(s_index_d, i);
                        osioki->hearts[i].part = *part;
                        osioki->hearts[i].used = 1;
                        n++;
                    }
                    i++;
                    if (i >= 3)
                        break;
                }
            }
        }
        if (Layout_IsMotionStop((Layout *)&osioki->hpLayout)) {
            osioki->hpAnim = -1;
            for (unsigned int i = 0; i < 3; i++) {
                if (osioki->hearts[i].used)
                    osioki->hearts[i].done = 1;
            }
        }
    }
    void *h = Layout_GetMob((Layout *)&osioki->hpLayout);
    if (h) {
        Apply(h, &osioki->hearts[0], g_OsiokiOsHp01Part);
        Apply(h, &osioki->hearts[1], g_OsiokiOsHp02Part);
        Apply(h, &osioki->hearts[2], g_OsiokiOsHp03Part);
    }
    OsiokiParams cur(osioki->params);
    if (osioki->mode == 4 || osioki->mode == 5 || osioki->mode == 6 || osioki->mode == 7 || osioki->mode == 8 ||
        osioki->mode == 13 || osioki->mode == 14) {
        Layout *layout = (Layout *)&osioki->selectLayout;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(layout, Layout_FindPart(layout, s_cursor00), (Vec2 *)&p);
        p.y += cur.cursor * 21.0f;
        Pos2W d(0.0f, cur.cursor * 21.0f);
        Layout_SetPartOffsetNamed(layout, s_answer, (const Vec2 *)&d);
        p.x -= g_ScreenCenter.x;
        p.y -= g_ScreenCenter.y;
        *(Pos2W *)&osioki->offset = p;
    }
}
