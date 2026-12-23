struct S1;
struct S1 { int f0; };
extern "C" int EffectHeap_Free(int);
extern "C" void Trail_Delete(S1* p0){ if (!(p0->f0 == 0)) { EffectHeap_Free(p0->f0); p0->f0 = 0; } if (!(p0 == 0)) { EffectHeap_Free((int)p0); } return; }
