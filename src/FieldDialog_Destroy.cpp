struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *D_08A2B548;
extern "C" void FieldDialog_Destroy(void){ if (D_08A2B548) { delete D_08A2B548; D_08A2B548 = 0; } }
