struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_SetFar(void*);
extern "C" void func_0882E20C(S* s){ Camera_SetFar(s->v); }
