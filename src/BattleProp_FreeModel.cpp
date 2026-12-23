struct S1;
struct S1 { int f0; };
extern "C" int FieldModel_Delete(int);
extern "C" void BattleProp_FreeModel(S1* p0){ if (p0->f0 == 0) { return; } FieldModel_Delete(p0->f0); p0->f0 = 0; return; }
