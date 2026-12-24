#include "game/actor_funcs.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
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
