struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F2D34(void*);
extern "C" void func_0882C50C(S* s){ func_088F2D34(s->v); }
