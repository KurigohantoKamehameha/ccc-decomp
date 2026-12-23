struct S1;
struct S1 { char pad0[0x160]; int f160; };
extern "C" int EffectName_FromId(int);
extern "C" S1* EffectSystem_CreateByName(int, int);
extern "C" void* EffectSystem_Create(int p0, int p1){ int r0 = EffectName_FromId(p0); S1* r1 = EffectSystem_CreateByName(r0, p1); if (r1 != 0) { r1->f160 = p0; return r1; } return r1; }
