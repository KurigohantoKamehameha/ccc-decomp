#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/frustum_funcs.h"

void Camera_TestSphere(Camera *o, void *a, float t)
{
    void *b = a;
    Camera_UpdateFrustum(o);
    Frustum_TestSphere((Vec3 *)b, (Plane *)&o->frustumPlanes, ((char *)&o->frustumCorners), 1, t);
}
