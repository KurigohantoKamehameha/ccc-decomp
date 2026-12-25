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
#include "game/battle_event_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/layout_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/chara_ids.h"

void BattleEvent_UpdateDisplay(EventState *state, unsigned char submit)
{
    if (state->id && state->active) {
        BattleUnit_ShowEffects(state, 4, 1);
        ((EventActor *)state->id)->Draw();
        if (submit && BattleUnit_HasShadow(state->kind, state->unitKind)) {
            RenderQueue_Select(1);
            int actor = state->id;
            DrawCommand *cmd = (DrawCommand *)*g_RenderQueue;
            cmd->op = 27;
            cmd->callback = BattleUnit_DrawShadow;
            cmd->actor = actor;
            *g_RenderQueue += sizeof(DrawCommand);
            *(int *)*g_RenderQueue = 0;
        }
    } else if (!state->active) {
        BattleUnit_ShowEffects(state, 4, 0);
    }
    if ((state->unitKind == CHARA_ARCHER || state->unitKind == CHARA_ARCHER_3) && state->kind == 31) {
        Battle *battle = Battle_Get();
        if (!battle || ((unsigned char *)battle)[0x48])
            Layout_Draw((Layout *)state->effect);
    }
    if (state->secondary) {
        int enabled = 1;
        if (state->unitKind == CHARA_KIARA && (!state->active || !state->secondaryActive))
            enabled = 0;
        if (enabled) {
            BattleUnit_ShowEffects(state, 0x100, 1);
            BattleProp_Draw((BattleProp *)state->secondary);
        } else {
            BattleUnit_ShowEffects(state, 0x100, 0);
        }
    }
}
}
