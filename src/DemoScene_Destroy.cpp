struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B650;
extern "C" void DemoScene_Destroy(void){ if (D_08A2B650) { delete D_08A2B650; D_08A2B650 = 0; } }
