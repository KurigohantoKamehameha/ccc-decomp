struct S { void* v; };
extern "C" void func_088E5E48(void*);
extern "C" void func_088B6D18(S* s){ func_088E5E48(s->v); }
