struct S1;
struct S1 { char pad0[0x58]; int f58; };
extern "C" S1* D_08A2BCA4;
extern "C" void srand(int p0){ D_08A2BCA4->f58 = p0; return; }
