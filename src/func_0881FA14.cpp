struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810BAC(void*);
extern "C" void func_0881FA14(S* s){ func_08810BAC(s->v); }
