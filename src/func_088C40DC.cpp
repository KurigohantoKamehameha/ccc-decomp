struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* D_08A29430;
extern "C" void func_088C40DC(void){ if (D_08A29430 == 0) { return; } D_08A29430->f48 = (D_08A29430->f48 & -3); return; }
