extern "C" void* BgField_Get(int, int, int, int);
extern "C" void func_0895F400(void*, int);
extern "C" void func_08961D74(int a, int b, int c, int d){ void* p = BgField_Get(a, b, c, d); if (p) func_0895F400(p, a); }
