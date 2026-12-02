struct H { int a, b; void* h; };
extern "C" void File_Free(void*);
extern "C" void func_088E3E6C(H* h){ if (h->h) { File_Free(h->h); h->h = 0; } }
