struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_ApplyProjection(void*);
extern "C" void func_0882E31C(S* s){ Camera_ApplyProjection(s->v); }
