extern "C" float *Camera_GetView(void *);
extern "C" void Gfx_SetViewMatrix(float *);

extern "C" void Camera_ApplyView(void *c)
{
    Gfx_SetViewMatrix(Camera_GetView(c));
}
