struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810DD0(void*);
extern "C" void func_0881FC68(S* s){ func_08810DD0(s->v); }
