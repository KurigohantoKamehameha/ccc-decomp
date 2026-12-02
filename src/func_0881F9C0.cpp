struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810A30(void*);
extern "C" void func_0881F9C0(S* s){ func_08810A30(s->v); }
