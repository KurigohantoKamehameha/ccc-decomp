extern "C" void* BgField_Get(int, int, int, int);
extern "C" void func_0895E2E8(void*, int);
extern "C" void func_08961500(int a, int b, int c, int d){ void* p = BgField_Get(a, b, c, d); if (p) func_0895E2E8(p, a); }
