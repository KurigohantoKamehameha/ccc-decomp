#include "game/vec.h"

struct T { char p[0x108]; Vec3 pos, rot; };
struct A { char p[0x1C]; int f1C; char q[0x3F0 - 0x20]; char f3F0[0x934 - 0x3F0]; A *f934; };
extern "C" T *EffectSystem_Create(int, int); extern "C" void Model_GetWorldMatrixById(void *, int, Mat44A *); extern "C" float Actor_GetYaw(A *); extern "C" void func_0882DED4(int, int, int, float, float, float, float, float, float); extern "C" void Sound_PlaySeIndex(void *, int, bool, int, int, int);
extern "C" int D_08A27468; extern "C" void *g_Sound;
static inline void Se(int id, bool ch){ Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" void FieldTrap_ShowHit(A *a){ T *t = EffectSystem_Create(0x1007000, 1); if (t) { Mat44A m; Vec3 v; Model_GetWorldMatrixById(a->f3F0, 0, &m); v.x = m.m[3][0]; v.y = m.m[3][1]; v.z = m.m[3][2]; v.y += 0.75f; t->pos = v; v.x = 0.0f; v.y = (a->f1C & 0x4000) ? Actor_GetYaw(a->f934) : Actor_GetYaw(a); v.z = 0.0f; t->rot = v; }
 func_0882DED4(D_08A27468, 4, 0x1E, 0.0f, 0.25f, 0.75f, 0.75f, 140.0f, 140.0f); Se(0x5E, false); }
