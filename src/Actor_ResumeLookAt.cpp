struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_Resume(void*);
extern "C" void Actor_ResumeLookAt(S* s){ LookAt_Resume(s->v); }
