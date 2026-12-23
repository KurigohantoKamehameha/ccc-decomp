struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B530;
extern "C" void TitleScene_Destroy(void){ if (D_08A2B530) { delete D_08A2B530; D_08A2B530 = 0; } }
