struct H { int a, b; void* h; };
extern "C" void func_0890C958(void*);
extern "C" void func_088E3E6C(H* h){ if (h->h) { func_0890C958(h->h); h->h = 0; } }
