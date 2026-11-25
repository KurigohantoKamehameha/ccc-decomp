/* 0x088E2C74 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * End-of-frame vblank bookkeeping: adds the vblanks beyond 2 to the lag counter D_08A29750 (reset to 0 when the frame was on time), then clears the vblank counter. */
extern "C" int D_08A2974C;
extern "C" int D_08A29750;
extern "C" void func_088E2C74(void){ int t = 0; if (D_08A2974C - 2) t = D_08A2974C + D_08A29750 - 2; D_08A29750 = t; D_08A2974C = 0; }
