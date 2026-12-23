struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_SetMode(void*);
extern "C" void Actor_SetLookAtMode(S* s){ LookAt_SetMode(s->v); }
