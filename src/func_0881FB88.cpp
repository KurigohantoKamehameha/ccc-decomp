struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D2C(void*);
extern "C" void func_0881FB88(S* s){ func_08810D2C(s->v); }
