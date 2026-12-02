struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D40(void*);
extern "C" void func_0881FBC0(S* s){ func_08810D40(s->v); }
