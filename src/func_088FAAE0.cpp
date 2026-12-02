struct R { void* f0; };
extern "C" void File_Free(void*);
extern "C" void func_088FAAE0(R* r){ if (r->f0) { File_Free(r->f0); r->f0 = 0; } }
