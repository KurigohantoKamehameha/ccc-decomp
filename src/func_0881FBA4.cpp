struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D38(void*);
extern "C" void func_0881FBA4(S* s){ func_08810D38(s->v); }
