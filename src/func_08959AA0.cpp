struct S { char pad[0x50]; char v[4]; };
extern "C" void func_08874714(void*);
extern "C" void func_08959AA0(S* s){ func_08874714(s->v); }
