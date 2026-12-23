struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int FieldObj_Delete(int);
extern "C" int AreaShape_Delete(S1*);
extern "C" void AreaShape_DeleteWithObj(S1* p0){ if (!(p0 == 0)) { if (!(p0->f8 == 0)) { FieldObj_Delete(p0->f8); } AreaShape_Delete(p0); } return; }
