/* 0x0896B9A4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B640;
extern "C" void func_0896B9A4(void){ if (D_08A2B640) { delete D_08A2B640; D_08A2B640 = 0; } }
