struct S1;
struct S2;
struct S1 { char pad0[0xCD2]; short fCD2; short fCD4; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" S1 D_08AF5E18;
extern "C" S2 D_08B5D228;
extern "C" int Actor_FindByKind(int, S1*);
extern "C" int func_08827C40(int, int, int);
extern "C" void func_088BC3A4(void){ D_08AF5E18.fCD2 = -1; D_08AF5E18.fCD4 = -1; int r0 = Actor_FindByKind(0, (&D_08AF5E18)); if (r0 == 0) { return; } func_08827C40(r0, 0x1, (((D_08B5D228.f4 & 0x40) != 0) & 0xFF)); return; }
