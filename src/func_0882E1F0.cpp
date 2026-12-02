struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F2B38(void*);
extern "C" void func_0882E1F0(S* s){ func_088F2B38(s->v); }
