/* 0x0884E704 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x44C]; float f44C; float f450; };
extern "C" int D_08A27468;
extern "C" int func_0882E1F0(int, float);
extern "C" int func_0882E20C(int, float);
extern "C" int func_0884E704(S1* p0){ func_0882E1F0(D_08A27468, p0->f44C); int r1 = func_0882E20C(D_08A27468, p0->f450); return r1; }
