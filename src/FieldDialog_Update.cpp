struct S { char pad[0x50]; char v[4]; };
extern "C" void func_08874300(void*);
extern "C" void FieldDialog_Update(S* s){ func_08874300(s->v); }
