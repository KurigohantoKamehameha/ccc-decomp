struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_GetFar(void*);
extern "C" void GameCamera_GetFar(S* s){ Camera_GetFar(s->v); }
