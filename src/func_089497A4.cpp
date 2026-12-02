struct S { char pad[0x1A4]; void* v; };
extern "C" void func_0893FED8(void*);
extern "C" void func_089497A4(S* s){ func_0893FED8(s->v); }
