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
extern ScreenStateFunc D_089B4D8C;
extern const ScreenStateFunc DeadEnd_UpdateMain_method, DeadEnd_LoadAssets_method, DeadEnd_Unload_method,
    DeadEnd_ReleasePack_method, DeadEnd_Finish_method;
extern const char s_interface_deadend_deadend_txb[1], s_interface_deadend_badend_txb[1],
    s_interface_deadend_neverend_txb[1], s_interface_deadend_fin_txb[1], s_interface_deadend_continued_txb[1];
}

int DeadEnd_Open(int arg0, int kind)
{
    int temp_a1;
    int temp_v0;
    int var_s3;

    if (g_DeadEnd == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        var_s3 = 0;
        temp_v0 = (int)Mem_New(0xD0);
        if (temp_v0 != 0) {
            DeadEnd_Ctor((DeadEnd *)temp_v0, arg0, kind);
            var_s3 = temp_v0;
        }
        g_DeadEnd = (DeadEnd *)var_s3;
    }
    return g_DeadEnd != 0;
}

void DeadEnd_Close(void)
{
    if (g_DeadEnd) {
        g_DeadEnd->done = 1;
        g_DeadEnd = 0;
        (*(unsigned *)&g_GameState.flags) &= ~GAME_SCREEN_OPEN;
    }
}

int DeadEnd_IsDone(void)
{
    if (g_DeadEnd != 0) {
        return 0;
    }
    return 1;
}

struct V {
    unsigned char v;
    unsigned char f;
};

void DeadEnd_StartClose(DeadEnd *end)
{
    struct V t;
    t.v = 0;
    t.f = end->params.finished;
    DeadEnd_SetParam(((char *)&end->state), (const DeadEndParams *)&t);
}

void DeadEnd_Update(DeadEnd *end)
{
    DeadEndParams *params;
    DeadEnd_CallState(((char *)&end->state), end);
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

void DeadEnd_Dtor(DeadEnd *end, int f)
{
    if (end) {
        end->vtable = DeadEnd_vtable;
        DeadEndState_Dtor(((char *)&end->state), 2);
        Surface_Dtor(&end->image, 2);
        Task_Dtor((Task *)end, 0);
        if (f & 1)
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

typedef struct Sequence {
    char pad00[0x10];
    int step;
} Sequence;

typedef struct LoadAssetsSurface {
    Vec2A position;
    char pad10[0x10];
    unsigned int color;
    int visible;
    char pad28[0x10];
    int enabled;
    char pad3C[0x14];
} LoadAssetsSurface;

typedef struct Menu {
    char pad00[0x50];
    LoadAssetsSurface surface;
    Sequence sequence;
    unsigned char waiting;
    char padB5[3];
    int alpha;
    int fadeFrames;
    int reason;
} Menu;

void DeadEnd_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        const char *paths[5] = {s_interface_deadend_deadend_txb, s_interface_deadend_badend_txb,
            s_interface_deadend_neverend_txb, s_interface_deadend_fin_txb, s_interface_deadend_continued_txb};
        int reason = menu->reason;
        if (reason < 0) {
            reason = 0;
        } else if ((unsigned int)reason >= 5) {
            reason = 4;
        }
        if (!TexBank_Load((char *)paths[reason], 0x193, 0)) {
            DeadEnd_SetState((ScreenState *)&menu->sequence, DeadEnd_Unload_method, 0);
        }
        DeadEnd_SetPhase((ScreenState *)&menu->sequence, 1);
        break;
    }
    case 1: {
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        menu->surface.position = origin;
        Surface_SetResource((Surface *)&menu->surface, 0x1930000);
        menu->surface.color = 0xFFFFFFFFu;
        menu->surface.color &= 0x00FFFFFFu;
        menu->surface.enabled = 1;
        menu->surface.visible = 1;
        DeadEnd_SetState((ScreenState *)&menu->sequence, DeadEnd_UpdateMain_method, 0);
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

struct FinishView {
    unsigned char v;
    bool f;
};

void DeadEnd_Finish(DeadEnd *end)
{
    struct FinishView t;
    t.v = end->params.busy;
    t.f = true;
    DeadEnd_SetParam(((char *)&end->state), (const DeadEndParams *)&t);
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
    signed char a = end->alpha & 0xFF;
    end->image.color = (a & 0xFF) << 24 | (end->image.color >> 16 & 0xFF) << 16 | (end->image.color >> 8 & 0xFF) << 8 |
                       (end->image.color & 0xFF);
}

void DeadEnd_UpdateEventUi(DeadEnd *end)
{
    unsigned char *busy;
    void *o;
    switch (end->state.phase) {
    case 0:
        EventUI_Open(0, 0);
        o = (void *)EventUI_Get();
        if (o)
            EventUI_SetMotion((EventUI *)o, 4, 0);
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
    signed char a = end->alpha & 0xFF;
    end->image.color = (a & 0xFF) << 24 | (end->image.color >> 16 & 0xFF) << 16 | (end->image.color >> 8 & 0xFF) << 8 |
                       (end->image.color & 0xFF);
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
StateOf<DeadEndParams> *DeadEndState_Ctor(StateOf<DeadEndParams> *s)
{
    s->state.current = D_089B4D8C;
    s->state.previous = D_089B4D8C;
    s->state.phase = 0;
    s->params.busy = 1;
    s->params.finished = 0;
    return s;
}
}

void DeadEndState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void DeadEnd_CallState(const void *f, DeadEnd *deadEnd)
{
    if (*((const Fn *)f))
        (((O *)deadEnd)->**((const Fn *)f))();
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

void DeadEnd_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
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
