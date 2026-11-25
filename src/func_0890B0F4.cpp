/* 0x0890B0F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Switch on the save system state (+0x24) with empty cases (bodies compiled out). */
struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G* func_0890B188(void);
extern "C" void func_0890B0F4(void){ G* g = func_0890B188(); switch (g->f24) { case 0: break; case 1: break; case 2: break; case 3: break; case 4: break; } }
