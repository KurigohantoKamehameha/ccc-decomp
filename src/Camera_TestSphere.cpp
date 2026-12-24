#include "game/camera.h"

extern "C" void Camera_UpdateFrustum(Camera *, void *);
extern "C" void Frustum_TestSphere(void *, void *, void *, int, float);

extern "C" void Camera_TestSphere(Camera *o, void *a, float t)
{
    void *b = a;
    Camera_UpdateFrustum(o, b);
    Frustum_TestSphere(b, ((char *)&o->frustumPlanes), ((char *)&o->frustumCorners), 1, t);
}
