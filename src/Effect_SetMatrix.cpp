struct S1;
struct S1 { char pad0[0x90]; short f90; };
extern "C" int func_08998B90(void*, int);
extern "C" int Effect_SetMatrix(S1* p0, int p1){ p0->f90 = (p0->f90 | 0x20); func_08998B90(((char*)p0 + 16), p1); int r1 = func_08998B90(((char*)p0 + 80), p1); return r1; }
