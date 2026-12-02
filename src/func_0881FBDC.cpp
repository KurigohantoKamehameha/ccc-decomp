struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D54(void*);
extern "C" void func_0881FBDC(S* s){ func_08810D54(s->v); }
