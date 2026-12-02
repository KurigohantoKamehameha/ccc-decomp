struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088B6C88(void*);
extern "C" void func_08878798(S* s){ func_088B6C88(s->v); }
