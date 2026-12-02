struct S { char pad[0x290]; char v[4]; };
extern "C" void func_088B6C88(void*);
extern "C" void func_08898888(S* s){ func_088B6C88(s->v); }
