struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_BuildProjection(void*);
extern "C" void func_0882C528(S* s){ Camera_BuildProjection(s->v); }
