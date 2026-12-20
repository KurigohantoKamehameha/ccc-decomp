struct S { char pad[0x50]; char v[4]; };
extern "C" void Layout_Draw(void*);
extern "C" void func_088D52EC(S* s){ Layout_Draw(s->v); }
