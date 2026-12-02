struct S { char pad[0x4]; void* v; };
extern "C" void func_08918BE4(void*);
extern "C" void func_08916E30(S* s){ func_08918BE4(s->v); }
