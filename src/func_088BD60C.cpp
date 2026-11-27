/* 0x088BD60C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct P { char pad[0x50]; int f; };
extern "C" struct P *D_08A293E0;
extern "C" int func_088BD60C(void){ if (D_08A293E0 == 0) return 1; if (D_08A293E0->f >= 11) return 1; return 0; }
