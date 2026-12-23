#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct T { char p[0x108]; Vec3 pos; char p114[0xC]; Vec3 scale; } T;
extern void *g_Sound;
extern int D_08A27468;
T *EffectSystem_Create(int, int);
void Model_GetWorldMatrixById(void *, int, float *);
void func_0882DED4(int, int, int, float, float, float, float, float, float);
void FieldTrap_ShowBlast(char *o)
{
    T *t = EffectSystem_Create(0x1001001, 1);
    unsigned char z;
    if (t) {
        float m[16];
        Vec3 p, s;
        Model_GetWorldMatrixById(o + 0x3F0, 0, m);
        p.x = m[12];
        p.z = m[14];
        p.y = m[13] + 1.5f;
        s.x = 1.5f;
        s.y = 1.5f;
        s.z = 1.5f;
        t->pos = p;
        t->scale = s;
    }
    func_0882DED4(D_08A27468, 4, 30, 0.0f, 0.6f, 0.75f, 0.75f, 140.0f, 140.0f);
    Sound_PlaySeIndex(g_Sound, 0x4E, z = 0, 0, 0x7F, 0x40);
}
