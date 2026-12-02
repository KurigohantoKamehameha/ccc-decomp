struct K { int a, b, c, d, e; float f14; };
struct R { K* f0; };
extern "C" K* File_Load(void*, int, int, int, int, int);
extern "C" void func_08907910(R*);
extern "C" void func_08907858(R* r, void* src){ r->f0 = File_Load(src, 4, 0, -1, 0, 0); func_08907910(r); }
