struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810EE8(void*);
extern "C" void func_0881FB6C(S* s){ func_08810EE8(s->v); }
