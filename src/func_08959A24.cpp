/* 0x08959A24 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B548;
extern "C" void func_08959A24(void){ if (D_08A2B548) { delete D_08A2B548; D_08A2B548 = 0; } }
