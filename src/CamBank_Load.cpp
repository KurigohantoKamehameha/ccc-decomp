struct S1;
struct S1 { int f0; int f4; int f8; };
extern "C" S1* Mem_New(int);
extern "C" int PackFile_Load(int, int, int, int, int, int, int);
extern "C" int PackFile_GetCount(int);
extern "C" int Mem_NewArray(int);
extern "C" int CamBank_Relocate(S1*);
extern "C" void* CamBank_Load(int p0){ S1* r0 = Mem_New(0xC); if (r0 == 0) { return r0; } int r1 = PackFile_Load(p0, 0, 0, -1, 0, 0, 0); r0->f0 = r1; int r2 = PackFile_GetCount(r1); r0->f8 = r2; int r3 = Mem_NewArray((r2 << 3)); r0->f4 = r3; CamBank_Relocate(r0); return r0; }
