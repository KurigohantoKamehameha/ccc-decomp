struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B640;
extern "C" void GameOver_Destroy(void){ if (D_08A2B640) { delete D_08A2B640; D_08A2B640 = 0; } }
