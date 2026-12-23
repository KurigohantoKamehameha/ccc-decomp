struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_IsTurnDone(void*);
extern "C" void Actor_IsLookAtDone(S* s){ LookAt_IsTurnDone(s->v); }
