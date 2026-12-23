struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" int Model_ClearMotions(int);
extern "C" int Model_AddMotion(int, int);
extern "C" int Model_PlayMotion(int, int, int, int, int, float);
extern "C" int EffectModel_StartMotion(S1* p0){ Model_ClearMotions(p0->f4); Model_AddMotion(p0->f4, p0->f8); int r2 = Model_PlayMotion(p0->f4, 0, 0, 0x1, 0x1, 0.0f); return r2; }
