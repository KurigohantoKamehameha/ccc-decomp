/* 0x0896BCBC — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B648;
extern "C" void func_0896BCBC(void){ if (D_08A2B648) { delete D_08A2B648; D_08A2B648 = 0; } }
