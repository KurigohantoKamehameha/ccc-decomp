struct H { int a, b; void* h; };
extern "C" void* func_0890C820(const char*, int, int, int, int, int);
extern "C" void func_088E3E2C(H* h, const char* name){ h->h = func_0890C820(name, 0, 0, -1, 0, 0); }
