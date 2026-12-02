struct S1;
struct S1 { char pad0[0x1398]; int f1398; char pad139C[0x8]; int f13A4; };
extern "C" S1* D_08A29408;
extern "C" int func_088C119C(void){ if (!(D_08A29408 == 0)) { if (!(D_08A29408->f13A4 == 0)) { return 0x1; } return D_08A29408->f1398; } return 0; }
