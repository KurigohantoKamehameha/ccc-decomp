struct S1;
struct S2;
struct S1 { char pad0[0x10]; S2* f10; int f14; };
struct S2 { int f0[1]; };
extern "C" int MovieVideo_SetTime(S1* p0, int p1){ int ret = 0x0; p0->f10->f0[p0->f14] = p1; return ret; }
