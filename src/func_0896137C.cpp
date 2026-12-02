extern "C" void* BgField_Get(int, int, int, int);
extern "C" void func_0895DFC4(void*, int);
extern "C" void func_0896137C(int a, int b, int c, int d){ void* p = BgField_Get(a, b, c, d); if (p) func_0895DFC4(p, a); }
