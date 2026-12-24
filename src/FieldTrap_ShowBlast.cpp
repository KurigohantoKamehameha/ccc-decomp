#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/effect.h"
#include "game/effect_system_funcs.h"
#include "game/field_trap_funcs.h"

extern "C" {
extern void *g_Sound;
extern int g_Camera;
void Model_GetWorldMatrixById(void *, int, float *);
void GameCamera_StartShakeEx(int, int, int, float, float, float, float, float, float);

void FieldTrap_ShowBlast(Actor *actor)
{
    Effect *t = EffectSystem_Create(0x1001001, 1);
    unsigned char z;
    if (t) {
        float m[16];
        Vec3 p, s;
        Model_GetWorldMatrixById(((char *)actor) + 0x3F0, 0, m);
        p.x = m[12];
        p.z = m[14];
        p.y = m[13] + 1.5f;
        s.x = 1.5f;
        s.y = 1.5f;
        s.z = 1.5f;
        t->position = p;
        t->scale = s;
    }
    GameCamera_StartShakeEx(g_Camera, 4, 30, 0.0f, 0.6f, 0.75f, 0.75f, 140.0f, 140.0f);
    Sound_PlaySeIndex(g_Sound, 0x4E, z = 0, 0, 0x7F, 0x40);
}
}
