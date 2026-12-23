struct S { char pad[0x240]; unsigned char v; };
extern "C" void LookAt_Unhold(S* s){ s->v = 0; }
