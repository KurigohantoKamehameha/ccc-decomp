#include "game/addr.h"
#include "game/actor.h"
#include "game/field_funcs.h"
#include "game/field_obj.h"
#include "game/save.h"
#include "game/screen_fx_funcs.h"
#include "game/script_context_funcs.h"
#include "game/script_context_globals.h"

void ScriptContext_SetActor(Actor *actor)
{
    if (!actor) {
        g_ScriptContext.actor = 0;
        g_ScriptContext.target = 0;
        g_ScriptContext.leader = 0;
    } else {
        g_ScriptContext.actor = actor;
        g_ScriptContext.target = actor->nearestTarget;
        g_ScriptContext.leader = actor->leader;
    }
}

Addr ScriptContext_GetVarPtrStub(void)
{
    return 0;
}

// What a script's memory operand can point into. 0 and 1 are the script's own registers.
enum {
    VARS_NONE = 2,
    VARS_SAVE = 3,
    VARS_ACTOR = 5,
    VARS_TARGET = 6,
    VARS_LEADER = 7,
    VARS_STATE = 8,
    VARS_OBJECT = 9,
    VARS_FIELD = 10
};

void *ScriptContext_GetVarPtr(Script *script, int type, int index)
{
    Actor *actor;
    switch (type) {
    case VARS_NONE:
        return 0;
    case VARS_SAVE:
        switch (index) {
        case 0:
            return &g_ScriptContext.save->playerId;
        case 1:
            return &g_ScriptContext.save->servantId;
        case 2:
            return &g_ScriptContext.save->clearCount;
        case 3:
            return &g_ScriptContext.save->checkpointRound;
        case 4:
            return &g_ScriptContext.save->checkpointArea;
        case 5:
            return &g_ScriptContext.save->chapter;
        case 6:
            return &g_ScriptContext.save->f6C;
        case 7:
            return &g_ScriptContext.save->f74;
        case 8:
            return &g_ScriptContext.save->f7C;
        case 9:
            return &g_ScriptContext.save->f80;
        case 10:
            return &g_ScriptContext.save->servantCostume;
        case 11:
            return &g_ScriptContext.save->playerOutfit;
        case 12:
            return &g_ScriptContext.save->chosenServantId;
        }
        return 0;
    case VARS_STATE:
        switch (index) {
        case 0:
            return &g_ScriptContext.state->pauseMode;
        case 1:
            return &g_ScriptContext.state->flags;
        case 2:
            return &g_ScriptContext.state->nextArea;
        case 3:
            return &g_ScriptContext.state->fC;
        case 4:
            return &g_ScriptContext.state->entryPoint;
        case 5:
            return &g_ScriptContext.state->area;
        case 6:
            return &g_ScriptContext.state->f20;
        case 7:
            return &g_ScriptContext.state->screenParams[0];
        case 8:
            return &g_ScriptContext.state->screenParams[1];
        case 9:
            return &g_ScriptContext.state->screenParams[2];
        case 10:
            return &g_ScriptContext.state->screenParams[3];
        }
        return 0;
    case VARS_ACTOR:
    case VARS_TARGET:
    case VARS_LEADER:
        if (type == VARS_ACTOR)
            actor = g_ScriptContext.actor;
        else if (type == VARS_TARGET)
            actor = g_ScriptContext.target;
        else
            actor = g_ScriptContext.leader;
        switch (index) {
        case 0:
            return &actor->flags;
        case 1:
            return &actor->options;
        case 2:
            return &actor->stateFlags;
        case 3:
            return &actor->reactions;
        case 4:
            return &actor->actionFlags;
        case 5:
            return &actor->aiEvents;
        case 6:
            return &actor->speed;
        case 7:
            return &actor->f54;
        case 8:
            return &actor->acceleration;
        case 9:
            return &actor->f5C;
        case 10:
            return &actor->maxTurn;
        case 11:
            return &actor->fCC;
        case 12:
            return &actor->fD0;
        case 100:
            return &actor->buttons[0];
        case 101:
            return &actor->buttons[1];
        case 102:
            return &actor->buttons[2];
        case 200:
            return &actor->aiFlags;
        case 201:
            return &actor->aiSubState;
        case 202:
            return &actor->aiGoal;
        }
        return 0;
    case VARS_OBJECT:
        switch (index) {
        case 0:
            return &g_ScriptContext.object->kind;
        case 1:
            return &g_ScriptContext.object->scriptId;
        case 2:
            return &g_ScriptContext.object->id;
        case 3:
            return &g_ScriptContext.object->flags;
        case 4:
            return &g_ScriptContext.object->model;
        case 5:
            return &g_ScriptContext.object->radius;
        case 6:
            return &g_ScriptContext.object->drawFlags;
        }
        return 0;
    case VARS_FIELD:
        switch (index) {
        case 0:
            return (void *)Field_GetInfo();
        case 1:
            return 0;
        case 2:
            return 0;
        case 3:
            return 0;
        case 4:
            return 0;
        case 5:
            return 0;
        case 6:
            return 0;
        case 7:
            return 0;
        case 8:
            return 0;
        case 9:
            return 0;
        case 10:
            return 0;
        case 11:
            return 0;
        case 12:
            return (void *)ScriptContext_GetVarPtrStub();
        case 13:
            return (void *)ScreenFx_GetBarModePtr();
        case 14:
            return (void *)ScreenFx_GetScriptVar14Ptr();
        case 15:
            return (void *)ScreenFx_GetScriptVar15Ptr();
        }
        return 0;
    }
    return 0;
}
