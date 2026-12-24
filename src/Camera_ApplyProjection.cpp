extern "C" float *Camera_GetProjection(void *);
extern "C" void Gfx_SetProjectionMatrix(float *);

extern "C" void Camera_ApplyProjection(void *c)
{
    Gfx_SetProjectionMatrix(Camera_GetProjection(c));
}
