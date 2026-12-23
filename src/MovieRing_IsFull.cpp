struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int MovieSync_GetFlags(int, void*);
extern "C" int MovieRing_IsReadEnd(S1*);
extern "C" int Movie_RingFree(S1*);
extern "C" int MovieRing_IsFull(S1* p0){ int l0; MovieSync_GetFlags(p0->fC, (&l0)); int r1 = MovieRing_IsReadEnd(p0); if (!(r1 == 0)) { return 0x1; } int r2 = Movie_RingFree(p0); return ((unsigned int)r2 < 1); }
