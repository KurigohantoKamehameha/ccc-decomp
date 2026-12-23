struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A289C4;
extern "C" void IfModel_Close(void){ if (D_08A289C4) { delete D_08A289C4; D_08A289C4 = 0; } }
