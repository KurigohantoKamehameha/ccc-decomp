struct S1;
struct S1 { int f0; };
extern "C" char FieldModelSlot_Dtor[];
extern "C" int func_0884AB3C();
extern "C" int __vec_delete(int, int, int, void*, int, int);
extern "C" void func_0884AD98(S1* p0){ func_0884AB3C(); if (p0->f0 == 0) { return; } __vec_delete(p0->f0, -1, 0x6C0, (&FieldModelSlot_Dtor), 0x1, 0); p0->f0 = 0; return; }
