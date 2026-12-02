struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F35FC(void*);
extern "C" void func_0882E31C(S* s){ func_088F35FC(s->v); }
