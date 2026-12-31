#include "game/ref.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/task_globals.h"
#define Menu DeadEnd
#include "game/panel_surface.h"
#include "game/dead_end.h"
#include "game/dead_end_funcs.h"
#include "game/dead_end_global_funcs.h"
#include "game/dead_end_globals.h"
#include "game/dead_end_state_funcs.h"
#include "game/event_ui_funcs.h"
#include "game/game_flags.h"
#include "game/game_flow_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/state_of.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

extern "C" {
extern char g_DeadEndGlobalDtorNode[];
extern int __record_needed_destruction(void *);
extern ScreenStateFunc DeadEnd_NoState_method;
extern const ScreenStateFunc DeadEnd_UpdateMain_method, DeadEnd_LoadAssets_method, DeadEnd_Unload_method,
    DeadEnd_ReleasePack_method, DeadEnd_Finish_method;
extern const char s_interface_deadend_deadend_txb[UNSIZED], s_interface_deadend_badend_txb[UNSIZED],
    s_interface_deadend_neverend_txb[UNSIZED], s_interface_deadend_fin_txb[UNSIZED],
    s_interface_deadend_continued_txb[UNSIZED];
}

int DeadEnd_Open(int fadeFrames, int kind)
{
    if (g_DeadEnd == 0) {
        g_GameState.flags |= GAME_SCREEN_OPEN;
        DeadEnd *deadEnd = 0;
        DeadEnd *memory = (DeadEnd *)Mem_New(sizeof(DeadEnd));
        if (memory) {
            DeadEnd_Ctor(memory, fadeFrames, kind);
            deadEnd = memory;
        }
        g_DeadEnd = deadEnd;
    }
    return g_DeadEnd != 0;
}

void DeadEnd_Close(void)
{
    if (g_DeadEnd) {
        g_DeadEnd->done = 1;
        g_DeadEnd = 0;
        (g_GameState.flags) &= ~GAME_SCREEN_OPEN;
    }
}

int DeadEnd_IsDone(void)
{
    if (g_DeadEnd != 0) {
        return 0;
    }
    return 1;
}

void DeadEnd_StartClose(DeadEnd *end)
{
    struct DeadEndParams next;
    next.busy = 0;
    next.finished.v = end->params.finished;
    DeadEnd_SetParam(&end->state, &next);
}

void DeadEnd_Update(DeadEnd *end)
{
    DeadEndParams *params;
    DeadEnd_CallState(&end->state, end);
    params = &end->params;
    if (params->finished == 1) {
        DeadEnd_Close();
        if (end->kind == 0 || end->kind == 1 || end->kind == 2) {
            g_GameState.flags |= GAME_DEAD_END;
            GameFlow_RequestNext((GameFlow *)GameFlow_Get());
        }
    }
}

void DeadEnd_Draw(DeadEnd *end)
{
    int result = DeadEnd_IsState(&end->state, DeadEnd_UpdateMain_method);
    if (result == 0) {
        return;
    }
    Surface_Draw(&end->image);
}

extern "C" StateOf<DeadEndParams> *DeadEndState_Ctor(StateOf<DeadEndParams> *s);
extern "C" const ScreenStateFunc DeadEnd_LoadPack_method;

extern "C" DeadEnd *DeadEnd_Ctor(DeadEnd *deadEnd, unsigned int frames, unsigned int kind)
{
    Task_Ctor((Task *)deadEnd, 0);
    deadEnd->vtable = &DeadEnd_vtable;
    Surface_Ctor((Surface *)((char *)deadEnd + 0x50));
    DeadEndState_Ctor((StateOf<DeadEndParams> *)&deadEnd->state);
    deadEnd->alpha = 0;
    deadEnd->fadeFrames = frames;
    deadEnd->kind = kind;
    Task_AddChild(g_RootTask, (Task *)deadEnd);
    Task_SetPriority((Task *)deadEnd, 7);
    DeadEnd_SetState(&deadEnd->state, DeadEnd_LoadPack_method, false);
    if (deadEnd->fadeFrames <= 0)
        deadEnd->fadeFrames = 1;
    return deadEnd;
}

void DeadEnd_Dtor(DeadEnd *end, int flags)
{
    if (end) {
        end->vtable = DeadEnd_vtable;
        DeadEndState_Dtor(&end->state, 2);
        Surface_Dtor(&end->image, 2);
        Task_Dtor((Task *)end, 0);
        if (flags & 1)
            Mem_Free(end);
    }
}

void DeadEnd_UpdateMain(DeadEnd *end)
{
    if (end->kind == 2) {
        DeadEnd_UpdateEventUi(end);
        return;
    }
    DeadEnd_UpdateImage(end);
}

void DeadEnd_LoadPack(DeadEnd *end)
{
    DeadEnd_SetState(&end->state, DeadEnd_LoadAssets_method, 0);
}

void DeadEnd_LoadAssets(DeadEnd *end)
{
    switch (end->state.phase) {
    case 0: {
        REF(const char)
        paths[5] = {s_interface_deadend_deadend_txb, s_interface_deadend_badend_txb, s_interface_deadend_neverend_txb,
            s_interface_deadend_fin_txb, s_interface_deadend_continued_txb};
        int reason = end->kind;
        if (reason < 0) {
            reason = 0;
        } else if ((unsigned int)reason >= 5) {
            reason = 4;
        }
        if (!TexBank_Load((char *)paths[reason], 0x193, 0)) {
            DeadEnd_SetState(&end->state, DeadEnd_Unload_method, 0);
        }
        DeadEnd_SetPhase(&end->state, 1);
        break;
    }
    case 1: {
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        (*(Vec2A *)&end->image.pos) = origin;
        Surface_SetResource(&end->image, 0x1930000);
        end->image.color = 0xFFFFFFFFu;
        end->image.color &= 0x00FFFFFFu;
        end->image.enabled = 1;
        end->image.layer = 1;
        DeadEnd_SetState(&end->state, DeadEnd_UpdateMain_method, 0);
        break;
    }
    }
}

void DeadEnd_Unload(DeadEnd *end)
{
    TexBank_Free(0x193);
    DeadEnd_SetState(&end->state, DeadEnd_ReleasePack_method, 0);
}

void DeadEnd_ReleasePack(DeadEnd *end)
{
    DeadEnd_SetState(&end->state, DeadEnd_Finish_method, 0);
}

void DeadEnd_Finish(DeadEnd *end)
{
    struct DeadEndParams next;
    next.busy = end->params.busy;
    next.finished.v = true;
    DeadEnd_SetParam(&end->state, &next);
}

void DeadEnd_UpdateImage(DeadEnd *end)
{
    unsigned char *busy;
    switch (end->state.phase) {
    case 0:
        DeadEnd_SetPhase(&end->state, 1);
        end->alpha = 0;
        break;
    case 1:
        end->alpha += 0xFF / end->fadeFrames;
        end->alpha++;
        if (end->alpha >= 0xFF) {
            end->alpha = 0xFF;
            DeadEnd_SetPhase(&end->state, 2);
        }
        break;
    case 2:
        if (MenuInput_IsCirclePressed(-1))
            DeadEnd_StartClose(end);
        busy = &end->params.busy;
        if (!*busy)
            DeadEnd_SetPhase(&end->state, 3);
        break;
    case 3:
        end->alpha -= 0xFF / end->fadeFrames;
        if (end->alpha <= 0) {
            end->alpha = 0;
            DeadEnd_SetPhase(&end->state, 4);
        }
        break;
    case 4:
        DeadEnd_SetState(&end->state, DeadEnd_Unload_method, 0);
        break;
    }
    signed char alpha = end->alpha & 0xFF;
    end->image.color = (alpha & 0xFF) << 24 | (end->image.color >> 16 & 0xFF) << 16 |
                       (end->image.color >> 8 & 0xFF) << 8 | (end->image.color & 0xFF);
}

void DeadEnd_UpdateEventUi(DeadEnd *end)
{
    unsigned char *busy;
    void *ui;
    switch (end->state.phase) {
    case 0:
        EventUI_Open(0, 0);
        ui = (void *)EventUI_Get();
        if (ui)
            EventUI_SetMotion((EventUI *)ui, 4, 0);
        DeadEnd_SetPhase(&end->state, 1);
        end->alpha = 0;
        break;
    case 1:
        if (EventUI_Get()) {
            if (EventUI_IsReady())
                DeadEnd_SetPhase(&end->state, 2);
        } else {
            DeadEnd_SetPhase(&end->state, 2);
        }
        break;
    case 2:
        end->alpha += 0xFF / end->fadeFrames;
        end->alpha++;
        if (end->alpha >= 0xFF) {
            end->alpha = 0xFF;
            DeadEnd_SetPhase(&end->state, 3);
        }
        break;
    case 3:
        if (MenuInput_IsCirclePressed(-1))
            DeadEnd_StartClose(end);
        busy = &end->params.busy;
        if (!*busy)
            DeadEnd_SetPhase(&end->state, 4);
        break;
    case 4:
        end->alpha -= 0xFF / end->fadeFrames;
        if (end->alpha <= 0) {
            end->alpha = 0;
            DeadEnd_SetPhase(&end->state, 5);
        }
        break;
    case 5:
        EventUI_Close();
        DeadEnd_SetState(&end->state, DeadEnd_Unload_method, 0);
        break;
    }
    signed char alpha = end->alpha & 0xFF;
    end->image.color = (alpha & 0xFF) << 24 | (end->image.color >> 16 & 0xFF) << 16 |
                       (end->image.color >> 8 & 0xFF) << 8 | (end->image.color & 0xFF);
}

void DeadEnd_StaticInit(void)
{
    __record_needed_destruction(g_DeadEndGlobalDtorNode);
}

void DeadEndGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

extern "C" {
StateOf<DeadEndParams> *DeadEndState_Ctor(StateOf<DeadEndParams> *owner)
{
    owner->state.current = DeadEnd_NoState_method;
    owner->state.previous = DeadEnd_NoState_method;
    owner->state.phase = 0;
    owner->params.busy = 1;
    owner->params.finished = 0;
    return owner;
}
}

void DeadEndState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void DeadEnd_CallState(const void *state, DeadEnd *deadEnd)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)deadEnd), state);
}

void DeadEnd_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void DeadEnd_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    DeadEnd_SetStateRef(state, &copy, force);
}

void DeadEnd_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
}

void DeadEnd_SetParam(void *state, const DeadEndParams *deadEndParams)
{
    if (*deadEndParams != ((StateOf<DeadEndParams> *)state)->params) {
        DeadEndParams *params = &((StateOf<DeadEndParams> *)state)->params;
        signed char busy = deadEndParams->busy;
        signed char finished = deadEndParams->finished;
        params->busy = busy;
        params->finished = finished;
    }
}

bool DeadEnd_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool DeadEnd_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return DeadEnd_StateRefEquals(state, &copy);
}
