struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int MovieSync_GetFlags(int, void*);
extern "C" int MovieRing_IsReadEnd(S1* p0){ int l0; MovieSync_GetFlags(p0->fC, (&l0)); return ((l0 & 0x10) != 0); }
