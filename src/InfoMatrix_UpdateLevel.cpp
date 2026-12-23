struct S1;
struct S1 { char pad0[0x1224]; int f1224; char pad1228[0x5028]; int f6250; };
extern "C" int InfoMatrix_GetLevel(int);
extern "C" int InfoMatrix_UpdateLevel(S1* p0){ int r0 = InfoMatrix_GetLevel(p0->f1224); p0->f6250 = r0; return r0; }
