struct R { void* f0; };
extern "C" void* func_0890C820(void*, int, int, int, int, int);
extern "C" void func_088FAFBC(R*);
extern "C" void func_088FAB60(R* r, void* src){ r->f0 = func_0890C820(src, 4, 0, -1, 0, 0); func_088FAFBC(r); }
