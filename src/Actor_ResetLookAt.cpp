struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_Reset(void*);
extern "C" void Actor_ResetLookAt(S* s){ LookAt_Reset(s->v); }
