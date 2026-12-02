struct S1;
struct S1 { char pad0[0xCCE]; short fCCE; short fCD0; };
extern "C" S1 D_08AF5E18;
extern "C" int Equip_Find(int, int);
extern "C" int func_088BC3FC(void){ int r0 = Equip_Find(D_08AF5E18.fCCE, D_08AF5E18.fCD0); return r0; }
