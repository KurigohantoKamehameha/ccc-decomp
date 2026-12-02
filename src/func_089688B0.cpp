extern "C" void* Field_Get(int, int, int, int);
extern "C" void func_08967AA8(void*, int);
extern "C" void func_089688B0(int a, int b, int c, int d){ void* p = Field_Get(a, b, c, d); if (p) func_08967AA8(p, a); }
