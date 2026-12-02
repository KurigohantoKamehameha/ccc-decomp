struct R { void* f0; };
extern "C" void* File_Load(void*, int, int, int, int, int);
extern "C" void func_088FAFBC(R*);
extern "C" void func_088FAB60(R* r, void* src){ r->f0 = File_Load(src, 4, 0, -1, 0, 0); func_088FAFBC(r); }
