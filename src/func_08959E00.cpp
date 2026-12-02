struct S { char pad[0x50]; char v[4]; };
extern "C" void func_08873E34(void*);
extern "C" void func_08959E00(S* s){ func_08873E34(s->v); }
