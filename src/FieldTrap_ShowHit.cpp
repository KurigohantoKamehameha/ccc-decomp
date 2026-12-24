#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/effect.h"
extern "C" Effect *EffectSystem_Create(int, int);
extern "C" void Model_GetWorldMatrixById(void *, int, Mat44A *);
extern "C" void GameCamera_StartShakeEx(int, int, int, float, float, float, float, float, float);
extern "C" void Sound_PlaySeIndex(void *, int, bool, int, int, int);
extern "C" int g_Camera;
extern "C" void *g_Sound;

static inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

extern "C" void FieldTrap_ShowHit(Actor *actor)
{
    Effect *t = EffectSystem_Create(0x1007000, 1);
    if (t) {
        Mat44A m;
        Vec3 v;
        Model_GetWorldMatrixById(((char *)&actor->model), 0, &m);
        v.x = m.m[3][0];
        v.y = m.m[3][1];
        v.z = m.m[3][2];
        v.y += 0.75f;
        t->position = v;
        v.x = 0.0f;
        v.y = (actor->flags & 0x4000) ? Actor_GetYaw(actor->partner) : Actor_GetYaw(actor);
        v.z = 0.0f;
        t->rotation = v;
    }
    GameCamera_StartShakeEx(g_Camera, 4, 0x1E, 0.0f, 0.25f, 0.75f, 0.75f, 140.0f, 140.0f);
    Se(0x5E, false);
}
