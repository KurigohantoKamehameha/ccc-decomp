struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_Disable(void*);
extern "C" void Actor_DisableLookAt(S* s){ LookAt_Disable(s->v); }
