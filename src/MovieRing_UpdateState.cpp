struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int MovieSync_GetFlags(int, void*);
extern "C" int MovieRing_SetState(S1*, int);
extern "C" int MovieRing_UpdateState(S1* p0){ int l0; MovieSync_GetFlags(p0->fC, (&l0)); if (!((l0 & 0xFF) != 0xFF)) { MovieRing_SetState(p0, 0x3); } return 0; }
