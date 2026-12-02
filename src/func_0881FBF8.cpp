struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D64(void*);
extern "C" void func_0881FBF8(S* s){ func_08810D64(s->v); }
