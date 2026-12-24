#include "game/camera_funcs.h"
#include "game/gfx_funcs.h"

void Camera_ApplyView(void *c)
{
    Gfx_SetViewMatrix((const float *)Camera_GetView((Camera *)c));
}
