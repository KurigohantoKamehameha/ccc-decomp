struct S1;
struct S1 { int f0; };
extern "C" int FieldModel_New(int, int, int, int);
extern "C" int BattleProp_LoadModel(S1* p0, int p1){ int r0 = FieldModel_New(p1, 0x1, 0, 0); p0->f0 = r0; return (r0 != 0); }
