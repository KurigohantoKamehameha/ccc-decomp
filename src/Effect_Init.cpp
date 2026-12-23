struct S1;
struct S1 { char pad0[0xF8]; int fF8; int fFC; int f100; };
extern "C" int EffectRef_Clear();
extern "C" int Effect_ResetTransform(S1*);
extern "C" int Effect_ClearTracks(S1*);
extern "C" int EffectHandle_New();
extern "C" int Effect_Init(S1* p0){ EffectRef_Clear(); Effect_ResetTransform(p0); Effect_ClearTracks(p0); int r3 = EffectHandle_New(); p0->fF8 = r3; int r4 = EffectHandle_New(); p0->fFC = r4; int r5 = EffectHandle_New(); p0->f100 = r5; return r5; }
