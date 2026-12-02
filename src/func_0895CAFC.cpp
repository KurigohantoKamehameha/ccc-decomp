struct S1;
struct S1 { int f0; char pad4[0x3800]; int f3804; };
extern "C" int memset(void*, int, int);
extern "C" void* func_0895CAFC(S1* p0){ p0->f0 = 0; p0->f3804 = 0; memset(((char*)p0 + 4), 0, 0x1800); memset(((char*)p0 + 6148), 0, 0x2000); return p0; }
