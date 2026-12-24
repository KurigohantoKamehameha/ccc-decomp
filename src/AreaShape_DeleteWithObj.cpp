struct S1;
struct S1 { char pad0[0x8]; int fieldObj; };
extern "C" int FieldObj_Delete(int);
extern "C" int AreaShape_Delete(S1*);
extern "C" void AreaShape_DeleteWithObj(S1* p0){ if (!(p0 == 0)) { if (!(p0->fieldObj == 0)) { FieldObj_Delete(p0->fieldObj); } AreaShape_Delete(p0); } return; }
