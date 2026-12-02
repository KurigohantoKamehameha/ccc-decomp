struct S { char pad[0x4]; void* v; };
extern "C" void func_08918C38(void*);
extern "C" void func_08916E4C(S* s){ func_08918C38(s->v); }
