#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
#include "game/render_task.h"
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
extern int g_OsiokiStages[UNSIZED];
extern StateOf<OsiokiParams> *OsiokiState_Ctor(StateOf<OsiokiParams> *s);
extern char g_OsiokiPakPath[64];
extern char g_OsiokiDatPath[];
extern char g_OsiokiTxbPath[];
extern struct Vec2 g_OsiokiTextSize;
extern REF(const char) g_OsiokiListFont00Part;
extern REF(const char) g_OsiokiListFont01Part;
extern REF(const char) g_OsiokiListFont02Part;
extern REF(const char) g_OsiokiListFont00Part2;
extern REF(const char) g_OsiokiOsHp01Part;
extern REF(const char) g_OsiokiOsHp02Part;
extern REF(const char) g_OsiokiOsHp03Part;
int printf(const char *, ...);
extern ScreenStateFunc Osioki_NoState_method;
extern const ScreenStateFunc Osioki_UpdateMain_method, Osioki_LoadPack_method, Osioki_LoadAssets_method,
    Osioki_Unload_method, Osioki_UpdateClose_method, Osioki_UpdateOpen_method;
extern const char s_pack_osioki[UNSIZED], s_pack_osioki_s[UNSIZED], s_pack_osioki_s_pak[UNSIZED], s_os_hp_00[UNSIZED],
    s_sg_bg[UNSIZED], s_bg_00[UNSIZED], s_list_add02_01[UNSIZED], s_list_add02_02[UNSIZED], s_cursor00[UNSIZED],
    s_index_d[UNSIZED], s_answer[UNSIZED];
extern char s_sos_s_dat[], s_interface_osioki[], s_sos_s_txb[], s_interface_osioki_msg_bin[UNSIZED],
    s_effect_field_ef_evt_Punish_efp[UNSIZED], s_interface_osioki_os_start_dat[UNSIZED],
    s_interface_osioki_os_select_dat[UNSIZED], s_interface_osioki_os_cur_dat[UNSIZED],
    s_interface_osioki_os_filter_dat[UNSIZED], s_interface_osioki_os_hp_all_dat[UNSIZED],
    s_interface_osioki_os_mot_mob[UNSIZED], s_interface_sg_sg_mot_mob[UNSIZED],
    s_interface_osioki_os_select_txb[UNSIZED];
}

struct T;

bool Osioki_Open(int stage)
{
    if (!g_Osioki && Osioki_IsValidStage(stage)) {
        T *opened = 0;
        T *osioki = (T *)Mem_New(0x940);
        if (osioki) {
            Osioki_Ctor((Osioki *)osioki, stage);
            opened = osioki;
        }
        g_Osioki = (Osioki *)opened;
        g_OsiokiChoice = -1;
    }
    return g_Osioki != 0;
}

void Osioki_Close(int unused, int unused2, int unused3, int unused4)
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

void Osioki_SetMode(int kind, int modeStep, int firstEffect, int secondEffect)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_StartMode(g_Osioki, kind, modeStep, firstEffect, secondEffect, firstEffect, secondEffect);
}

int Osioki_IsValidStage(int stage)
{
    for (unsigned i = 0; i < 7; i++)
        if (stage == g_OsiokiStages[i])
            return 1;
    return 0;
}

int Osioki_IsValidMode(int mode)
{
    if (mode < 0)
        return 0;
    if (!(mode < 15))
        return 0;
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

void Osioki_Damage(int damage)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_ApplyDamage(g_Osioki, damage, damage);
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
    int result = Osioki_GetModeDone(g_Osioki);
    return ((unsigned int)result < 1);
}

void *Osioki_Ctor(Osioki *osioki, int charaId)
{
    int i;
    Task_Ctor((Task *)osioki, 0);
    osioki->vtable = Osioki_vtable;
    Layout_Init(&osioki->startLayout);
    Layout_Init(&osioki->selectLayout);
    Layout_Init(&osioki->cursorLayout);
    Layout_Init(&osioki->filterLayout);
    Layout_Init(&osioki->charaLayout);
    Layout_Init(&osioki->sgLayout);
    Layout_Init(&osioki->hpLayout);
    FileBuf_Ctor(&osioki->text);
    OsiokiState_Ctor((StateOf<OsiokiParams> *)(&osioki->state));
    osioki->mode = -1;
    osioki->modeStep = 0;
    osioki->charaId = charaId;
    osioki->offset.x = 0.0f;
    osioki->offset.y = 0.0f;
    osioki->f340 = 0;
    osioki->hpAnim = -1;
    osioki->hp = 3;
    osioki->damage = 0;
    __vec_new(&osioki->hearts, 3, 0x1F0, OsiokiPaths_Ctor);
    osioki->effectPack = 0;
    osioki->firstEffect = 6;
    osioki->secondEffect = 6;
    osioki->effect = 0;
    osioki->openedEffects = 0;
    Task_AddChild(g_RootTask, (Task *)osioki);
    Task_SetPriority((Task *)osioki, 7);
    Osioki_SetState(&osioki->state, Osioki_LoadPack_method, 0);
    g_OsiokiHp = osioki->hp;
    return osioki;
}

void Osioki_Dtor(Osioki *osioki, int flags)
{
    if (osioki) {
        osioki->vtable = Osioki_vtable;
        OsiokiState_Dtor(&osioki->state, 2);
        FileBuf_Dtor((Addr)&osioki->text, 2);
        Layout_Delete(&osioki->hpLayout, 2);
        Layout_Delete(&osioki->sgLayout, 2);
        Layout_Delete(&osioki->charaLayout, 2);
        Layout_Delete(&osioki->filterLayout, 2);
        Layout_Delete(&osioki->cursorLayout, 2);
        Layout_Delete(&osioki->selectLayout, 2);
        Layout_Delete(&osioki->startLayout, 2);
        Task_Dtor((Task *)osioki, 0);
        if (flags & 1)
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

void Osioki_UpdateMain(Osioki *osioki)
{
    switch (osioki->mode) {
    case 0:
        Osioki_UpdateMode0(osioki);
        return;
    case 1:
        Osioki_UpdateMode1(osioki);
        return;
    case 2:
        Osioki_UpdateMode2(osioki);
        return;
    case 3:
        Osioki_UpdateMode3(osioki);
        return;
    case 4:
        Osioki_UpdateMode4(osioki);
        return;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        Osioki_UpdateChoice(osioki);
        return;
    case 9:
        Osioki_UpdateMode9(osioki);
        return;
    case 10:
        Osioki_UpdateMode10(osioki);
        return;
    case 11:
        Osioki_UpdateMode11(osioki);
        return;
    case 12:
        Osioki_UpdateMode12(osioki);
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
            if (!EffectSystem_IsAlive((Addr)osioki->effect)) {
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
    Layout_Release(&screen->startLayout);
    Layout_Release(&screen->cursorLayout);
    Layout_Release(&screen->selectLayout);
    Layout_Release(&screen->filterLayout);
    Layout_Release(&screen->charaLayout);
    Layout_Release(&screen->sgLayout);
    Layout_Release(&screen->hpLayout);
    if (screen->effectPack) {
        EffectSystem_RemovePack((Addr)screen->effectPack);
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
    Osioki_SetState(&screen->state, Osioki_ReleasePack_method, '\0');
}

extern const ScreenStateFunc Osioki_Finish_method;
extern char s_pack_osioki_pak[UNSIZED];

void Osioki_ReleasePack(Osioki *osioki)
{
    Pak_Release((Addr)s_pack_osioki_pak);
    Addr path = (Addr)Osioki_MakePakPath(osioki, osioki->charaId, 1);
    if (ObjFile_FindEntry((const char *)path))
        Pak_Release(path);
    Osioki_SetState(&osioki->state, Osioki_Finish_method, 0);
}

void Osioki_Finish(int unused0, int unused1, int unused2, int unused3)
{
    Osioki_Close(unused0, unused1, unused2, unused3);
}

void Osioki_UpdateMode0(Osioki *screen)
{
    if (*(int *)((char *)screen + 0x340) == 0) {
        struct {
            OsiokiParams next;
            REF(Osioki) owner;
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
        REF(Osioki) owner;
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
        REF(Osioki) owner;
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
        REF(Osioki) owner;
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
    Osioki_UpdateOneChoice(screen);
}

void Osioki_UpdateChoice(Osioki *osioki)
{
    if (osioki->modeStep == 0) {
        Osioki_UpdateTwoChoices(osioki);
        return;
    }
    Osioki_UpdateOneChoice(osioki);
}

void Osioki_UpdateMode9(Osioki *screen)
{
    struct {
        OsiokiParams next;
        REF(Osioki) owner;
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
        REF(Osioki) owner;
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
            void *seq = &osioki->state;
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
            seq = &osioki->state;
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
        REF(Osioki) owner;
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
        REF(Layout) volatile front;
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
        Osioki_PlayEffect(screen->firstEffect);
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
        Osioki_ToggleLayoutFlags(screen, 0);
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

int Osioki_GetModeDone(Osioki *osioki)
{
    volatile unsigned char ready = osioki->params.ready;
    return ready;
}

void Osioki_ShowOneChoice(Osioki *osioki)
{
    Layout_ClearFlags(&osioki->filterLayout, g_LayoutHidden);
    Layout_ClearFlags(&osioki->selectLayout, g_LayoutHidden);
    Layout_ClearFlags(&osioki->cursorLayout, g_LayoutHidden);
    Layout_PlayMotion(&osioki->filterLayout, 0xB, 0, 0);
    Layout_PlayMotion(&osioki->selectLayout, 2, 0, 0);
}

void Osioki_ShowTwoChoices(Osioki *osioki)
{
    Layout_ClearFlags(&osioki->filterLayout, g_LayoutHidden);
    Layout_ClearFlags(&osioki->selectLayout, g_LayoutHidden);
    Layout_ClearFlags(&osioki->cursorLayout, g_LayoutHidden);
    Layout_PlayMotion(&osioki->filterLayout, 0xB, 0, 0);
    Layout_PlayMotion(&osioki->selectLayout, 3, 0, 0);
}

void Osioki_PlayMotion12(Osioki *osioki)
{
    Layout_ClearFlags(&osioki->hpLayout, g_LayoutHidden);
    Layout_PlayMotion(&osioki->hpLayout, 0xC, 1, 0);
}

void Osioki_PlayMotion14(Osioki *osioki)
{
    Layout_PlayMotion(&osioki->hpLayout, 0xE, 1, 0);
}

int Osioki_IsHpMotionDone(Osioki *osioki)
{
    return Layout_IsMotionStop(&osioki->hpLayout);
}

void Osioki_ApplyDamage(Osioki *osioki, int usedDamage, int unused)
{
    if (osioki->hp > 0) {
        int left = osioki->hp - usedDamage;
        osioki->hpAnim = 0;
        if (left < 0) {
            osioki->hp = 0;
            osioki->damage = left + usedDamage;
        } else {
            osioki->hp = left;
            osioki->damage = usedDamage;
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

void Osioki_CreateEffect(Osioki *osioki, int kind, int unused)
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
            effect->flags |= EFFECT_DRAWN_BACK;
            if (id == 4)
                osioki->effect = effect;
        }
    }
}

void Osioki_DeleteEffect(Osioki *osioki)
{
    if (osioki->effect == 0)
        return;
    Effect_RequestEnd((Effect *)osioki->effect);
    osioki->effect = 0;
}

char *Osioki_MakePakPath(Osioki *osioki, int unused, unsigned char alternate)
{
    const char *name = Osioki_GetCharaCode(osioki, osioki->charaId);
    char *path;
    if (!name)
        return 0;
    path = g_OsiokiPakPath;
    memset(path, 0, 64);
    if (alternate == 0)
        sprintf(path, s_pack_osioki_s, name);
    else
        sprintf(path, s_pack_osioki_s_pak, name);
    return path;
}

void *Osioki_MakeDatPath(Osioki *osioki, int unused)
{
    Addr result = (Addr)Osioki_GetCharaCode(osioki, osioki->charaId);
    if (result == 0) {
        return 0;
    }
    memset(&g_OsiokiDatPath, 0, 0x40);
    sprintf((char *)&g_OsiokiDatPath, (const char *)&s_sos_s_dat, &s_interface_osioki, result);
    return &g_OsiokiDatPath;
}

void *Osioki_MakeTxbPath(Osioki *osioki, int unused)
{
    Addr result = (Addr)Osioki_GetCharaCode(osioki, osioki->charaId);
    if (result == 0) {
        return 0;
    }
    memset(&g_OsiokiTxbPath, 0, 0x40);
    sprintf((char *)&g_OsiokiTxbPath, (const char *)&s_sos_s_txb, &s_interface_osioki, result);
    return &g_OsiokiTxbPath;
}

const char *Osioki_GetCharaCode(Osioki *osioki, int unused)
{
    return SgEntry_GetCharaCode((int)(osioki->charaId));
}

struct __attribute__((aligned(16))) VZ : Vec2WA {
    VZ()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

static inline void DrawSecondListText(Osioki *osioki, Layout *layout)
{
    VZ pos;
    Layout_ReadPartPos(layout, g_OsiokiListFont00Part2, pos);
    pos.y += g_LayoutTextScale.y * 0.5f;
    LayoutColor partColor = Layout_GetPartColorNamed(layout, g_OsiokiListFont00Part2);
    int textIndex = 1;
    if (osioki->mode == 6)
        textIndex = 3;
    else if (osioki->mode == 7)
        textIndex = 5;
    else if (osioki->mode == 8)
        textIndex = 7;
    else if (osioki->mode == 13)
        textIndex = 9;
    else if (osioki->mode == 14)
        textIndex = 11;
    const char *text = (const char *)Chunk_Find(&osioki->text, osioki->charaId * 13 + textIndex);
    if (text)
        Layout_DrawText(
            layout, (const Vec2 *)&pos, (const Vec2 *)((Vec2WA *)&g_LayoutTextScale), text, partColor.word, 0, 3);
}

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
                VZ pos;
                Layout_ReadPartPos(layout, g_OsiokiListFont00Part, pos);
                pos.y += g_LayoutTextScale.y * 0.5f;
                LayoutColor color = Layout_GetPartColorNamed(layout, g_OsiokiListFont00Part);
                int textId = osioki->charaId * 13;
                const char *text = (const char *)Chunk_Find(&osioki->text, textId);
                if (text)
                    Layout_DrawText(layout, (const Vec2 *)&pos, (const Vec2 *)((Vec2WA *)&g_LayoutTextScale), text,
                        color.word, 0, 3);
            } else if (osioki->mode == 5 || osioki->mode == 6 || osioki->mode == 7 || osioki->mode == 8 ||
                       osioki->mode == 13 || osioki->mode == 14) {
                if (osioki->modeStep == 0) {
                    int firstText = 1, secondText = 2;
                    if (osioki->mode == 6) {
                        firstText = 3;
                        secondText = 4;
                    } else if (osioki->mode == 7) {
                        firstText = 5;
                        secondText = 6;
                    } else if (osioki->mode == 8) {
                        firstText = 7;
                        secondText = 8;
                    } else if (osioki->mode == 13) {
                        firstText = 9;
                        secondText = 10;
                    } else if (osioki->mode == 14) {
                        firstText = 11;
                        secondText = 12;
                    }
                    VZ pos;
                    Layout_ReadPartPos(layout, g_OsiokiListFont01Part, pos);
                    pos.y += g_LayoutTextScale.y * 0.5f;
                    LayoutColor color = Layout_GetPartColorNamed(layout, g_OsiokiListFont01Part);
                    if (which == 0) {
                        color.rgba[0] = 0x4C;
                        color.rgba[1] = 6;
                        color.rgba[2] = 6;
                    }
                    const char *text = (const char *)Chunk_Find(&osioki->text, osioki->charaId * 13 + firstText);
                    if (text)
                        Layout_DrawText(layout, (const Vec2 *)&pos, (const Vec2 *)((Vec2WA *)&g_LayoutTextScale), text,
                            color.word, 0, 3);
                    {
                        VZ pos;
                        Layout_ReadPartPos(layout, g_OsiokiListFont02Part, pos);
                        pos.y += g_LayoutTextScale.y * 0.5f;
                        LayoutColor color = Layout_GetPartColorNamed(layout, g_OsiokiListFont02Part);
                        if (which == 1) {
                            color.rgba[0] = 0x4C;
                            color.rgba[1] = 6;
                            color.rgba[2] = 6;
                        }
                        const char *text = (const char *)Chunk_Find(&osioki->text, osioki->charaId * 13 + secondText);
                        if (text)
                            Layout_DrawText(layout, (const Vec2 *)&pos, (const Vec2 *)((Vec2WA *)&g_LayoutTextScale),
                                text, color.word, 0, 3);
                    }
                } else {
                    DrawSecondListText(osioki, layout);
                }
            }
            LayoutColor partColor = Layout_GetPartColorNamed(layout, s_cursor00);
            int partCount = osioki->cursorLayout.partCount;
            for (int i = 0; i < partCount; i++)
                Layout_SetPartColor(&osioki->cursorLayout, i, partColor);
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
        FileRef_Load((Addr)s_interface_osioki_msg_bin, (FileRef *)&g_OsiokiText.data, (Addr)&g_OsiokiText.size);
        FileRef_Set((PopupDialog *)&osioki->text, (Addr)g_OsiokiText.data, g_OsiokiText.size);
        Sound_LoadBank(g_Sound, 14);
        osioki->effectPack = File_Load(s_effect_field_ef_evt_Punish_efp, 0, 0, -1, 0, 0);
        EffectSystem_AddPack((Addr)osioki->effectPack, 1, 0);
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
    OsiokiParams params = osioki->params;
    switch (osioki->state.phase) {
    case 0: {
        Layout_Setup(&osioki->startLayout, 0x432, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->selectLayout, 0x433, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->cursorLayout, 0x434, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->filterLayout, 0x435, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->charaLayout, 0x436, 0x433, 0x295, 0, 1);
        Layout_Setup(&osioki->sgLayout, 0x42C, 0x42C, 0x265, 0, 1);
        Layout_Setup(&osioki->hpLayout, 0x437, 0x433, 0x294, 0, 1);
        Layout_ShowPartNamed(&osioki->hpLayout, s_os_hp_00, 0);
        PartId charaParts[1] = {{s_sg_bg, 0x134000C}};
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(&osioki->charaLayout, charaParts[i].name, charaParts[i].id);
        PartId filterParts[1] = {{s_bg_00, 0x134000C}};
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(&osioki->filterLayout, filterParts[i].name, filterParts[i].id);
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
    }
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
                Osioki_PlayEffect(screen->firstEffect);
                break;
            case 1:
                Osioki_PlayEffect((int)screen->secondEffect);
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
        Osioki_ToggleLayoutFlags(screen, 0);
        FinishedChoice next(screen->params);
        next.params.ready = 1;
        ScreenState *state = &screen->state;
        Osioki_SetParam(state, (const OsiokiParams *)&next.params);
        Osioki_SetPhase(state, 3);
        break;
    }
    }
}

void Osioki_StartMode(
    Osioki *osioki, int kind, int modeStep, int firstEffect, int secondEffect, int unused, int unused2)
{
    if (!Osioki_IsValidMode(kind))
        return;
    OsiokiParams params = osioki->params;
    if (!params.ready)
        return;
    params.cursor = 0;
    params.ready = 0;
    char *state = (char *)&osioki->state;
    Osioki_SetParam(state, &params);
    Osioki_SetPhase((ScreenState *)state, 0);
    osioki->mode = kind;
    osioki->modeStep = modeStep;
    osioki->f340 = 0;
    osioki->firstEffect = firstEffect;
    osioki->secondEffect = secondEffect;
    switch (kind) {
    case 0: {
        Layout *layout = &osioki->startLayout;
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
        Layout *layout = &osioki->charaLayout;
        Layout_ClearFlags(layout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(layout, 7, 0, 0);
        break;
    }
    case 10: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *layout = &osioki->charaLayout;
        Layout_ClearFlags(layout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(layout, 8, 0, 0);
        break;
    }
    case 11: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *layout = &osioki->charaLayout;
        Layout_ClearFlags(layout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(layout, 16, 0, 0);
        break;
    }
    case 12: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *layout = &osioki->charaLayout;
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
StateOf<OsiokiParams> *OsiokiState_Ctor(StateOf<OsiokiParams> *owner)
{
    owner->state.current = Osioki_NoState_method;
    owner->state.previous = Osioki_NoState_method;
    owner->state.phase = 0;
    owner->params.cursor = 0;
    owner->params.cursorState = 0;
    owner->params.ready = 1;
    return owner;
}
}

void OsiokiState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

typedef void (Osioki::*Fn)();

void Osioki_CallState(const void *state, Osioki *osioki)
{
    if (HAS_METHOD(state))
        CALL_METHOD(osioki, state);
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

inline bool operator==(const OsiokiParams &x, const OsiokiParams &y)
{
    return x.cursor == y.cursor && x.cursorState == y.cursorState && x.ready == y.ready;
}

inline bool operator!=(const OsiokiParams &x, const OsiokiParams &y)
{
    return !(x == y);
}

void Osioki_SetParam(void *state, const OsiokiParams *params)
{
    if (*params != ((StateOf<OsiokiParams> *)state)->params)
        ((StateOf<OsiokiParams> *)state)->params = *params;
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

void *OsiokiPaths_Ctor(OsiokiHeart *osiokiHeart)
{
    osiokiHeart->used = 0;
    osiokiHeart->done = 0;
    memset(osiokiHeart, 0, 0x1E0);
    return osiokiHeart;
}

struct Key {
    float a, b, c, d, e;
    int f, g, h;
};

inline void Apply(void *h, OsiokiHeart *slot, REF(const char) & name)
{
    if (slot->used) {
        MobPart *part = (MobPart *)LayoutMob_GetPartNamed((Mob *)h, name);
        if (part) {
            slot->part.flags &= ~RENDER_TASK_NO_IMAGE;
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
    Layout_Update(&osioki->sgLayout);
    Layout_Update(&osioki->charaLayout);
    Layout_Update(&osioki->filterLayout);
    Layout_Update(&osioki->selectLayout);
    Layout_Update(&osioki->cursorLayout);
    Layout_Update(&osioki->startLayout);
    Layout_Update(&osioki->hpLayout);
    if (osioki->hpAnim == 0) {
        void *h = Layout_GetMob(&osioki->hpLayout);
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
        if (Layout_IsMotionStop(&osioki->hpLayout)) {
            osioki->hpAnim = -1;
            for (unsigned int i = 0; i < 3; i++) {
                if (osioki->hearts[i].used)
                    osioki->hearts[i].done = 1;
            }
        }
    }
    void *h = Layout_GetMob(&osioki->hpLayout);
    if (h) {
        Apply(h, &osioki->hearts[0], g_OsiokiOsHp01Part);
        Apply(h, &osioki->hearts[1], g_OsiokiOsHp02Part);
        Apply(h, &osioki->hearts[2], g_OsiokiOsHp03Part);
    }
    OsiokiParams cur(osioki->params);
    if (osioki->mode == 4 || osioki->mode == 5 || osioki->mode == 6 || osioki->mode == 7 || osioki->mode == 8 ||
        osioki->mode == 13 || osioki->mode == 14) {
        Layout *layout = &osioki->selectLayout;
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(layout, s_cursor00, pos);
        pos.y += cur.cursor * 21.0f;
        Pos2W d(0.0f, cur.cursor * 21.0f);
        Layout_SetPartOffsetNamed(layout, s_answer, (const Vec2 *)&d);
        pos.x -= g_ScreenCenter.x;
        pos.y -= g_ScreenCenter.y;
        *(Pos2W *)&osioki->offset = pos;
    }
}
