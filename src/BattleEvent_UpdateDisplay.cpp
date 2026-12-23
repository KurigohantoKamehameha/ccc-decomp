#include "game/battle_events.h"
#include "game/layout.h"

struct EventActor {
    char pad00[0x1C04];
    virtual void Refresh();
    virtual void Draw();
};

struct DrawCommand {
    int op;
    void (*callback)(int);
    int actor;
};

extern "C" {
#include "game/battle.h"
void func_0884368C(EventState *, int, int);
int func_088400DC(int, int);
void RenderQueue_Select(int);
void func_088400B4(int);
void Layout_Draw(void *);
void func_0883E108(void *);
extern int *g_RenderQueue;

void BattleEvent_UpdateDisplay(EventState *state, unsigned char submit)
{
    if (state->id && state->active) {
        func_0884368C(state, 4, 1);
        ((EventActor *)state->id)->Draw();
        if (submit && func_088400DC(state->kind, state->unitKind)) {
            RenderQueue_Select(1);
            int actor = state->id;
            DrawCommand *cmd = (DrawCommand *)*g_RenderQueue;
            cmd->op = 27;
            cmd->callback = func_088400B4;
            cmd->actor = actor;
            *g_RenderQueue += sizeof(DrawCommand);
            *(int *)*g_RenderQueue = 0;
        }
    } else if (!state->active) {
        func_0884368C(state, 4, 0);
    }
    if ((state->unitKind == 18 || state->unitKind == 33) && state->kind == 31) {
        Battle *battle = Battle_Get();
        if (!battle || ((unsigned char *)battle)[0x48]) Layout_Draw(state->effect);
    }
    if (state->secondary) {
        int enabled = 1;
        if (state->unitKind == 40 && (!state->active || !state->secondaryActive)) enabled = 0;
        if (enabled) {
            func_0884368C(state, 0x100, 1);
            func_0883E108(state->secondary);
        } else {
            func_0884368C(state, 0x100, 0);
        }
    }
}
}
