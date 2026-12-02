struct S1;
struct S1 { int f0; };
extern "C" int File_Free(int);
extern "C" int func_0880555C(S1* p0){ int r0 = File_Free(p0->f0); p0->f0 = 0; return r0; }
