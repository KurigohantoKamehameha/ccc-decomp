struct S { char pad[0x23E]; unsigned char v; };
extern "C" void LookAt_Enable(S* s){ s->v = 0; }
