/* 0x08958074 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B538;
extern "C" void func_08958074(void){ if (D_08A2B538) { delete D_08A2B538; D_08A2B538 = 0; } }
