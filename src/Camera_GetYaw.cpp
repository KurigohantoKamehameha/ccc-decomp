#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/vfpu_funcs.h"

float Camera_GetYaw(Camera *c)
{
    Camera_GetView(c);
    return sceVfpuScalarAtan2(c->view[8], c->view[10]);
}
