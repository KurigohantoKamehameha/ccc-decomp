struct S1;
struct S1 { char pad0[0x904]; int f904; int f908; };
extern "C" int func_08988760(int, int, int, int, int, int);
extern "C" void func_0880B690(S1* p0){ if (!(p0->f904 == 0)) { func_08988760(p0->f904, -1, 0x1C, 0, 0x1, 0); p0->f904 = 0; } p0->f908 = 0; return; }
