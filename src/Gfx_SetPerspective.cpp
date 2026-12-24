extern "C" {
extern float g_ScreenWidth, D_08A2972C, g_ScreenAspect, D_08A29734, g_FarPlane;
extern float g_ProjectionMatrix[16];
float cosf(float);
float sinf(float);
void Gfx_SetProjectionMatrix(float *);

void Gfx_SetPerspective(float fov, float width, float height, float znear, float zfar)
{
    float c, s, cot, asp, d, sum;
    g_ScreenWidth = width;
    D_08A2972C = height;
    g_ScreenAspect = width / height;
    D_08A29734 = znear;
    g_FarPlane = zfar;
    c = cosf(fov * 0.5f);
    s = sinf(fov * 0.5f);
    cot = c / s;
    asp = 1.0f / g_ScreenAspect;
    d = 1.0f / (znear - zfar);
    sum = znear + zfar;
    g_ProjectionMatrix[0] = asp * cot;
    g_ProjectionMatrix[1] = 0.0f;
    g_ProjectionMatrix[2] = 0.0f;
    g_ProjectionMatrix[3] = 0.0f;
    g_ProjectionMatrix[4] = 0.0f;
    g_ProjectionMatrix[5] = cot;
    g_ProjectionMatrix[6] = 0.0f;
    g_ProjectionMatrix[7] = 0.0f;
    g_ProjectionMatrix[8] = 0.0f;
    g_ProjectionMatrix[9] = 0.0f;
    g_ProjectionMatrix[10] = d * sum;
    g_ProjectionMatrix[11] = -1.0f;
    g_ProjectionMatrix[12] = 0.0f;
    g_ProjectionMatrix[13] = 0.0f;
    g_ProjectionMatrix[14] = 2.0f * znear * zfar * d;
    g_ProjectionMatrix[15] = 0.0f;
    Gfx_SetProjectionMatrix(g_ProjectionMatrix);
}
}
