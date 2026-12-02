struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810CDC(void*);
extern "C" void func_0881FB08(S* s){ func_08810CDC(s->v); }
