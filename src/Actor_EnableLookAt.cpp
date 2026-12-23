struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_Enable(void*);
extern "C" void Actor_EnableLookAt(S* s){ LookAt_Enable(s->v); }
