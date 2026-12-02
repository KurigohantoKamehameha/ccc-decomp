struct S1;
struct S1 { char pad0[0x440]; int f440; int f444; };
extern "C" void func_088504E4(S1* p0, int p1){ p0->f440 = 0; p0->f444 = p1; }
