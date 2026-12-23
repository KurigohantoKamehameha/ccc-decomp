struct S1;
struct S1 { int f0; int f4; int f8; int fC; };
extern "C" char TexRef_Ctor[];
extern "C" S1* TexBank_FindFree(void*);
extern "C" int __vec_new(int, int, int, void*);
extern "C" int TexBank_SetSlot(int, int);
extern "C" void* TexBank_New(int p0, int p1){ int l0; S1* r0 = TexBank_FindFree((&l0)); if (r0 == 0) { return 0; } int r1 = __vec_new(0, p1, 0x18, (&TexRef_Ctor)); r0->f8 = r1; r0->f0 = p0; r0->f4 = p1; r0->fC = 0; TexBank_SetSlot(p0, l0); return r0; }
