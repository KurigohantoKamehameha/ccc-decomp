struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F2E30(void*);
extern "C" void func_0882E0F8(S* s){ func_088F2E30(s->v); }
