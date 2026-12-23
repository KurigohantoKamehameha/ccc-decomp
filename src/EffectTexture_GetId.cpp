struct S { char pad[0x4]; signed char v; };
extern "C" signed char EffectTexture_GetId(S* s){ return s->v; }
