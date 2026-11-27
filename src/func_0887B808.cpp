/* 0x0887B808 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct P { char pad[0x50]; int f; };
extern "C" struct P *D_08A289C4;
extern "C" int func_0887B808(void){ if (D_08A289C4 == 0) return 1; if (D_08A289C4->f == 0) return 1; return 0; }
