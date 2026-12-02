extern "C" void* BgField_Get(int, int, int, int);
extern "C" void func_08962558(void*, int);
extern "C" void func_08961414(int a, int b, int c, int d){ void* p = BgField_Get(a, b, c, d); if (p) func_08962558(p, a); }
