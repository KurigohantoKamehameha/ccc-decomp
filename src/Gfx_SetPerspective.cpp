extern "C" {
extern float D_08A29728, D_08A2972C, D_08A29730, D_08A29734, D_08A29738;
extern float g_ProjectionMatrix[16];
float func_08988E4C(float);
float func_08988F74(float);
void Gfx_SetProjectionMatrix(float *);
void Gfx_SetPerspective(float fov, float width, float height, float znear, float zfar) {
    float c, s, cot, asp, d, sum;
    D_08A29728 = width;
    D_08A2972C = height;
    D_08A29730 = width / height;
    D_08A29734 = znear;
    D_08A29738 = zfar;
    c = func_08988E4C(fov * 0.5f);
    s = func_08988F74(fov * 0.5f);
    cot = c / s;
    asp = 1.0f / D_08A29730;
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
