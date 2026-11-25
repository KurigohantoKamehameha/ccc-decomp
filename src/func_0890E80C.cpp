/* 0x0890E80C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Pad constructor: sampling mode analog, cycle 0, input enabled, counters reset. */
struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" int sceCtrlSetSamplingMode(int);
extern "C" int sceCtrlSetSamplingCycle(int);
extern "C" void func_0890E89C(Pad*);
extern "C" void func_0890E8CC(Pad*, unsigned char, unsigned char);
extern "C" Pad* func_0890E80C(Pad* p){ unsigned char on = 1; sceCtrlSetSamplingMode(1); sceCtrlSetSamplingCycle(0); p->b0 = on; p->f4 = 0; p->f8 = 0; func_0890E89C(p); func_0890E8CC(p, 1, 0); return p; }
