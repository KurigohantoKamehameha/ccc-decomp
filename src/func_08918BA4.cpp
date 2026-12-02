struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_08918C88();
extern "C" int func_08918CC0(S1*);
extern "C" int func_08918BA4(S1* p0){ int ret = 0x0; func_08918C88(); p0->f4 = 0; func_08918CC0(p0); return ret; }
