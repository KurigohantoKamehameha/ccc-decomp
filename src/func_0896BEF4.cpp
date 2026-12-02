/* 0x0896BEF4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B650;
extern "C" void func_0896BEF4(void){ if (D_08A2B650) { delete D_08A2B650; D_08A2B650 = 0; } }
