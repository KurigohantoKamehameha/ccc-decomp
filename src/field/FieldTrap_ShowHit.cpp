#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/effect.h"
#include "game/effect_system_funcs.h"
#include "game/sound_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/model_funcs.h"
#include "game/camera_globals.h"
#include "game/sound_globals.h"
extern "C" void GameCamera_StartShakeEx(int, int, int, float, float, float, float, float, float);

static inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void FieldTrap_ShowHit(Actor *actor)
{
    Effect *effect = EffectSystem_Create(0x1007000, 1);
    if (effect) {
        Mat44A m;
        Vec3 v;
        Model_GetWorldMatrixById(&actor->model, 0, &m);
        v.x = m.m[3][0];
        v.y = m.m[3][1];
        v.z = m.m[3][2];
        v.y += 0.75f;
        effect->position = v;
        v.x = 0.0f;
        v.y = (actor->flags & 0x4000) ? Actor_GetYaw(actor->partner) : Actor_GetYaw(actor);
        v.z = 0.0f;
        effect->rotation = v;
    }
    GameCamera_StartShakeEx((int)g_Camera, 4, 0x1E, 0.0f, 0.25f, 0.75f, 0.75f, 140.0f, 140.0f);
    Se(0x5E, false);
}
