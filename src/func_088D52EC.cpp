struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088B6B04(void*);
extern "C" void func_088D52EC(S* s){ func_088B6B04(s->v); }
