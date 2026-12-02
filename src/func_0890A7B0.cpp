struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };
struct R { K* f0; };
extern "C" K* func_0890C820(void*, int, int, int, int, int);
extern "C" void func_0890AB0C(R*);
extern "C" void func_0890A7B0(R* r, void* src){ r->f0 = func_0890C820(src, 0, 0, -1, 0, 0); func_0890AB0C(r); }
