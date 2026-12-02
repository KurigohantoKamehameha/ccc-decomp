/* 0x08918054 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int func_08916E4C(int, void*);
extern "C" int func_08918028(S1*);
extern "C" int func_089180B0(S1*);
extern "C" int func_08918054(S1* p0){ int l0; func_08916E4C(p0->fC, (&l0)); int r1 = func_08918028(p0); if (!(r1 == 0)) { return 0x1; } int r2 = func_089180B0(p0); return ((unsigned int)r2 < 1); }
