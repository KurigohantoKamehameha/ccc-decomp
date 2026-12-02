struct S1;
struct S1 { char pad0[0x2738]; unsigned char f2738; };
extern "C" S1* D_08A29408;
extern "C" void func_088C0F3C(void){ if (D_08A29408 == 0) { return; } D_08A29408->f2738 = 0x1; return; }
