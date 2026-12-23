struct O { char pad[0x160]; char m160[0x80]; char m1E0[4]; };
extern "C" void Camera_UpdateFrustum(O*, void*);
extern "C" void Frustum_TestSphere(void*, void*, void*, int, float);
extern "C" void Camera_TestSphere(O* o, void* a, float t){ void* b = a; Camera_UpdateFrustum(o, b); Frustum_TestSphere(b, o->m1E0, o->m160, 1, t); }
