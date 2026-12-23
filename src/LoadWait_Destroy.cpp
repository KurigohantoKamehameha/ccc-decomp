struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B648;
extern "C" void LoadWait_Destroy(void){ if (D_08A2B648) { delete D_08A2B648; D_08A2B648 = 0; } }
