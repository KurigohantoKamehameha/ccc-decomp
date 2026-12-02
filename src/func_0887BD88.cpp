struct S1;
struct S1 { int f0; };
extern "C" int memset(S1*, int, int);
extern "C" void* func_0887BD88(S1* p0){ memset(p0, 0, 0x5EC); p0->f0 = -1; return p0; }
