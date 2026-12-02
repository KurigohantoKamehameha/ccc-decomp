struct K { int a, b, c, d, e; float f14; };
struct R { K* f0; };
extern "C" void File_Free(void*);
extern "C" void func_089077D8(R* r){ if (r->f0) { File_Free(r->f0); r->f0 = 0; } }
