struct S { char pad[0x14B7]; char v[4]; };
extern "C" void func_088057A0(void*);
extern "C" void func_08805F44(S* s){ func_088057A0(s->v); }
