#include "game/vec.h"
#include "game/game_camera.h"
#include "game/actor_funcs.h"
extern "C" void Vfpu_Vec3Add(Vec3W *, Vec3W *, Vec3W *);
extern "C" void GameCamera_ClampYaw(GameCamera *, Vec3W *);

extern "C" void GameCamera_UpdateFixed(GameCamera *camera)
{
    Vec3W pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    GameCamera *actor = (GameCamera *)Actor_FindByKind(camera->actorKind);
    if (actor) {
        Vec3W *base = (Vec3W *)Actor_BackupPos((Actor *)actor);
        Vec3W copy, sum;
        pos.x = base->x;
        pos.y = base->y;
        pos.z = base->z;
        Vfpu_Vec3Add(&sum, &pos, &camera->eyeOffset);
        copy.x = sum.x;
        copy.y = sum.y;
        copy.z = sum.z;
        pos = copy;
        GameCamera_ClampYaw(camera, &pos);
        (*(Vec3W *)&camera->target) = pos;
    }
}
