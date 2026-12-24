#include "game/vec.h"
#include "game/actor.h"
extern "C" {

void *memset(void *, int, unsigned int);
void Actor_DeleteStepEffects(Actor *);
inline void Set(Vec3WA &v, float x, float y, float z) { v.x = x; v.y = y; v.z = z; }
void Actor_Reset(Actor *s)
{
    Set(s->position, 0, 0, 0);
    s->prevPosition = s->position;
    Set(s->rot, 0, 0, 0);
    s->prevRot = s->rot;
    s->scale.x = 1.0f;
    Set(s->velocity, 0, 0, 0);
    s->moveFlags = 0;
    s->moving = 0;
    s->f340 = 0;
    s->aiPos.x = 0;
    s->aiPos.y = 0;
    s->aiPos.z = 0;
    s->action = 0;
    s->currentAction = -1;
    s->primaryAction = -1;
    s->f20 = 0;
    s->options = 1;
    s->stateFlags = 0;
    s->reactions = 0;
    s->f48 = 0;
    s->f4C = 0;
    s->f7C = 18000;
    s->speed = 0;
    s->acceleration = 0;
    s->f54 = 0;
    s->f5C = 0;
    s->hidden = 0;
    s->nextHidden = 0;
    s->groundAttr = 0;
    s->onGround = 0;
    s->f84 = -1;
    memset(s->hitIds, -1, 0x40);
    s->hitIdCount = 0;
    s->f80 = 0;
    s->f70 = 0;
    s->f6C = 0;
    s->blinkTime = 0;
    s->fE4 = 0;
    s->f958 = 0;
    s->f28 = 1;
    s->usedItemCategory = -1;
    s->usedItemId = -1;
    s->usedSkill = -1;
    s->f1B88 = 0;
    s->timer = 0;
    s->targetActor = 0;
    memset(&s->f3E0, 0, 0x10);
    s->f3E8 = -1;
    s->firstLock = 0;
    s->secondLock = 0;
    s->reappearDelay = 0;
    s->lookPose = 0;
    s->partFades = 0;
    s->partFadeCount = 0;
    s->glassColorId = 0;
    s->legColorId = 0;
    s->hiShapeShown = 0;
    s->tintMode = 0;
    s->f1BA4 = 0;
    s->battleEnemyId = -1;
    s->f1BC8 = -1;
    s->scriptEntry = -1;
    s->overlayState = 0;
    memset(&s->followFlags, 0, 0x10);
    s->drawDistance = 16.0f;
    s->speedScale = 1.0f;
    s->f1BD8 = 1.0f;
    s->cooldown = 0;
    s->f1BD0 = -1;
    Actor_DeleteStepEffects(s);
}
}
