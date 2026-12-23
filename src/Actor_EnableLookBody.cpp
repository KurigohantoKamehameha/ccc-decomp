struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_EnableBody(void*);
extern "C" void Actor_EnableLookBody(S* s){ LookAt_EnableBody(s->v); }
