struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_GetNear(void*);
extern "C" void GameCamera_GetNear(S* s){ Camera_GetNear(s->v); }
