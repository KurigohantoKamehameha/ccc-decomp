struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810E18(void*);
extern "C" void func_0881FB50(S* s){ func_08810E18(s->v); }
