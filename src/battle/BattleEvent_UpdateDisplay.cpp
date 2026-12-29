#include "game/unit_events.h"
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

void BattleEvent_UpdateDisplay(BattleUnit *unit, unsigned char submit)
{
    if (unit->actor && unit->visible) {
        BattleUnit_ShowEffects(unit, 4, 1);
        ((EventActor *)unit->actor)->Draw();
        if (submit && BattleUnit_HasShadow(unit->state, unit->kind)) {
            RenderQueue_Select(1);
            int actor = (int)unit->actor;
            DrawCommand *cmd = (DrawCommand *)*g_RenderQueue;
            cmd->op = 27;
            cmd->callback = BattleUnit_DrawShadow;
            cmd->actor = actor;
            *g_RenderQueue += sizeof(DrawCommand);
            *(int *)*g_RenderQueue = 0;
        }
    } else if (!unit->visible) {
        BattleUnit_ShowEffects(unit, 4, 0);
    }
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && unit->state == 31) {
        Battle *battle = Battle_Get();
        if (!battle || ((unsigned char *)battle)[0x48])
            Layout_Draw((Layout *)unit->layout);
    }
    if (unit->prop) {
        int enabled = 1;
        if (unit->kind == CHARA_KIARA && (!unit->visible || !unit->propVisible))
            enabled = 0;
        if (enabled) {
            BattleUnit_ShowEffects(unit, 0x100, 1);
            BattleProp_Draw((BattleProp *)unit->prop);
        } else {
            BattleUnit_ShowEffects(unit, 0x100, 0);
        }
    }
}
}
