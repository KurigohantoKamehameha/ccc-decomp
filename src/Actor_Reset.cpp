#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/actor_actions.h"
extern "C" {
void *memset(void *, int, unsigned int);

inline void Set(Vec3WA &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

void Actor_Reset(Actor *actor)
{
    Set(actor->position, 0, 0, 0);
    actor->prevPosition = actor->position;
    Set(actor->rot, 0, 0, 0);
    actor->prevRot = actor->rot;
    actor->scale.x = 1.0f;
    Set(actor->velocity, 0, 0, 0);
    actor->moveFlags = 0;
    actor->moving = 0;
    actor->aiGoal = 0;
    actor->aiPos.x = 0;
    actor->aiPos.y = 0;
    actor->aiPos.z = 0;
    actor->action = ACTION_IDLE;
    actor->currentAction = ACTION_NONE;
    actor->primaryAction = ACTION_NONE;
    actor->assetFlags = 0;
    actor->options = 1;
    actor->stateFlags = 0;
    actor->reactions = 0;
    actor->actionFlags = 0;
    actor->aiEvents = 0;
    actor->frameCounter = 18000;
    actor->speed = 0;
    actor->acceleration = 0;
    actor->f54 = 0;
    actor->f5C = 0;
    actor->hidden = 0;
    actor->nextHidden = 0;
    actor->groundAttr = 0;
    actor->onGround = 0;
    actor->serial = -1;
    memset(actor->hitIds, -1, 0x40);
    actor->hitIdCount = 0;
    actor->f80 = 0;
    actor->fadeStep = 0;
    actor->f6C = 0;
    actor->blinkTime = 0;
    actor->safeTime = 0;
    actor->footprintDelay = 0;
    actor->motionMode = 1;
    actor->usedItemCategory = -1;
    actor->usedItemId = -1;
    actor->usedSkill = -1;
    actor->skillCost = 0;
    actor->timer = 0;
    actor->targetActor = 0;
    memset(&actor->autoWinCount, 0, 0x10);
    actor->pendingTrigger = -1;
    actor->firstLock = 0;
    actor->secondLock = 0;
    actor->reappearDelay = 0;
    actor->lookPose = 0;
    actor->partFades = 0;
    actor->partFadeCount = 0;
    actor->glassColorId = 0;
    actor->legColorId = 0;
    actor->hiShapeShown = 0;
    actor->tintMode = 0;
    actor->f1BA4 = 0;
    actor->battleEnemyId = -1;
    actor->scriptMarker = -1;
    actor->scriptEntry = -1;
    actor->overlayState = 0;
    memset(&actor->followFlags, 0, 0x10);
    actor->drawDistance = 16.0f;
    actor->speedScale = 1.0f;
    actor->baseSpeedScale = 1.0f;
    actor->cooldown = 0;
    actor->scriptMotion = -1;
    Actor_DeleteStepEffects(actor);
}
}
