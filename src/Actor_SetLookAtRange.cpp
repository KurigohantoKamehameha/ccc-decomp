struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_SetRange(void*);
extern "C" void Actor_SetLookAtRange(S* s){ LookAt_SetRange(s->v); }
