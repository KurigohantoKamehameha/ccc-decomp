struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D78(void*);
extern "C" void func_0881FC14(S* s){ func_08810D78(s->v); }
