#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/effect.h"
#include "game/effect_system_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/sound_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/model_funcs.h"
#include "game/camera_globals.h"
#include "game/sound_globals.h"

static inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void FieldTrap_ShowHit(Actor *actor)
{
    Effect *effect = EffectSystem_Create(0x1007000, 1);
    if (effect) {
        Mat44A matrix;
        Vec3 vec;
        Model_GetWorldMatrixById(&actor->model, 0, &matrix);
        vec.x = matrix.m[3][0];
        vec.y = matrix.m[3][1];
        vec.z = matrix.m[3][2];
        vec.y += 0.75f;
        effect->position = vec;
        vec.x = 0.0f;
        vec.y = (actor->flags & 0x4000) ? Actor_GetYaw(actor->partner) : Actor_GetYaw(actor);
        vec.z = 0.0f;
        effect->rotation = vec;
    }
    GameCamera_StartShakeEx((GameCamera *)((int)g_Camera), 4, 0x1E, 0.0f, 0.25f, 0.75f, 0.75f, 140.0f, 140.0f);
    Se(0x5E, false);
}
