struct S { char pad[0x54]; void* v; };
extern "C" void func_0897A568(void*);
extern "C" void func_089773C4(S* s){ func_0897A568(s->v); }
