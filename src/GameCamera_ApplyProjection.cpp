struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_ApplyProjection(void*);
extern "C" void GameCamera_ApplyProjection(S* s){ Camera_ApplyProjection(s->v); }
