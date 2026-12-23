struct S1;
struct S1 { int f0; };
extern "C" char FieldModelSlot_Dtor[];
extern "C" int FieldMap_Release();
extern "C" int __vec_delete(int, int, int, void*, int, int);
extern "C" void FieldMap_DeleteModels(S1* p0){ FieldMap_Release(); if (p0->f0 == 0) { return; } __vec_delete(p0->f0, -1, 0x6C0, (&FieldModelSlot_Dtor), 0x1, 0); p0->f0 = 0; return; }
