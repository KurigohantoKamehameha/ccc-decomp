struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B538;
extern "C" void Backlog_DestroyInstance(void){ if (D_08A2B538) { delete D_08A2B538; D_08A2B538 = 0; } }
