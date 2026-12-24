struct S1;
struct S1 { int data; int size; };
extern "C" int Mem_NewArray(int, int);
extern "C" int IntRing_NewOrFail(S1* p0, int p1){ if (p1 == 0) { return 0; } if (p0->data != 0) { return 0; } p0->size = p1; int r0 = Mem_NewArray((p1 << 2), p0->data); p0->data = r0; return (r0 != 0); }
