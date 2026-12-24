#include "game/vec.h"
#include "game/camera.h"
extern "C" float *Camera_GetView(Camera *);
extern "C" void sceVfpuScalarAtan2(float, float);

extern "C" void Camera_GetYaw(Camera *c)
{
    Camera_GetView(c);
    sceVfpuScalarAtan2(c->view[8], c->view[10]);
}
