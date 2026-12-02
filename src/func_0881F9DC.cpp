struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810AC0(void*);
extern "C" void func_0881F9DC(S* s){ func_08810AC0(s->v); }
