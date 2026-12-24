#include "game/actor_funcs.h"
#include "game/effect.h"

extern "C" {
Effect *EffectSystem_Create(int, int);
void Model_GetWorldMatrixById(Model *, int, Mat44 *);
void Vfpu_Mat4Identity(Mat44 *);
void Effect_SetMatrix(Effect *, Mat44 *);
void FieldEffect_FollowActor(void);

void Actor_SpawnReappearEffect(Actor *actor)
{
    Effect *effect = EffectSystem_Create(0x22C5000, 1);
    if (effect) {
        Mat44 matrix, world;
        Model_GetWorldMatrixById(&actor->model, 0, &world);
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] -= world.m[3][0];
        matrix.m[3][1] -= world.m[3][1];
        matrix.m[3][2] -= world.m[3][2];
        Effect_SetMatrix(effect, &matrix);
        effect->updateCallback = (void *)FieldEffect_FollowActor;
        effect->updateArg = actor;
    }
}
}
