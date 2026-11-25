/* 0x0890BB08 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Resets the system state block (all clear, b29 = 1). */
struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G D_08A299D0;
extern "C" void func_0890BB08(void){ D_08A299D0.f0 = 0; D_08A299D0.f4 = 0; D_08A299D0.f8 = 0; D_08A299D0.fC = 0; D_08A299D0.f10 = 0; D_08A299D0.f14 = 0; D_08A299D0.f18 = 0; D_08A299D0.f1C = 0; D_08A299D0.b20 = 0; D_08A299D0.f24 = 0; D_08A299D0.b28 = 0; D_08A299D0.b29 = 1; }
