struct S { char pad[0x4]; void* v; };
extern "C" void func_0898505C(void*);
extern "C" void func_08976BE8(S* s){ func_0898505C(s->v); }
