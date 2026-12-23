struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_DisableBody(void*);
extern "C" void Actor_DisableLookBody(S* s){ LookAt_DisableBody(s->v); }
