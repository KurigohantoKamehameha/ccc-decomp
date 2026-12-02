struct S1;
struct S1 { char pad0[0x8]; int f8; int fC; };
extern "C" S1 D_08B5D228;
extern "C" int func_0898D2BC(S1*, int, int);
extern "C" int func_08806F50(void){ int r0 = func_0898D2BC((&D_08B5D228), 0, 0x64); D_08B5D228.f8 = -1; D_08B5D228.fC = -1; return r0; }
