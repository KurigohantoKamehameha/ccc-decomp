struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int func_08916E4C(int, void*);
extern "C" int func_08918028(S1*);
extern "C" int Movie_RingFree(S1*);
extern "C" int func_08918054(S1* p0){ int l0; func_08916E4C(p0->fC, (&l0)); int r1 = func_08918028(p0); if (!(r1 == 0)) { return 0x1; } int r2 = Movie_RingFree(p0); return ((unsigned int)r2 < 1); }
