struct S1;
struct S1 { int f0; int f4; };
extern "C" int Mem_NewArray(int, int);
extern "C" int PtrList_NewOrFail(S1* p0, int p1){ if (p1 == 0) { return 0; } if (p0->f0 != 0) { return 0; } p0->f4 = p1; int r0 = Mem_NewArray((p1 << 2), p0->f0); p0->f0 = r0; return (r0 != 0); }
