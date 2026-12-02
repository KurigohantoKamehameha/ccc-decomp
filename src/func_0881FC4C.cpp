struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D9C(void*);
extern "C" void func_0881FC4C(S* s){ func_08810D9C(s->v); }
