struct S1;
struct S1 { char pad0[0xBC]; int fBC; };
extern "C" S1* D_08A29550;
extern "C" void Choice_Prepare(int p0){ if (D_08A29550 != 0) { D_08A29550->fBC = p0; return; } return; }
