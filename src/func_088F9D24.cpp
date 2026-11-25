/* 0x088F9D24 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Restores 3D render state: depth mask off, texture map mode 0, then a saved GU state. */
extern "C" void sceGuDepthMask(int);
extern "C" void sceGuTexMapMode(int, int, int);
extern "C" void func_089963E4(int);
extern "C" int D_08B6B3C0;
extern "C" void func_088F9D24(void){ sceGuDepthMask(0); sceGuTexMapMode(0, 0, 0); func_089963E4(D_08B6B3C0); }
