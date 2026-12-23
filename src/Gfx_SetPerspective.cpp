extern "C" {
extern float D_08A29728, D_08A2972C, D_08A29730, D_08A29734, D_08A29738;
extern float D_08AAF100[16];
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
    D_08AAF100[0] = asp * cot;
    D_08AAF100[1] = 0.0f;
    D_08AAF100[2] = 0.0f;
    D_08AAF100[3] = 0.0f;
    D_08AAF100[4] = 0.0f;
    D_08AAF100[5] = cot;
    D_08AAF100[6] = 0.0f;
    D_08AAF100[7] = 0.0f;
    D_08AAF100[8] = 0.0f;
    D_08AAF100[9] = 0.0f;
    D_08AAF100[10] = d * sum;
    D_08AAF100[11] = -1.0f;
    D_08AAF100[12] = 0.0f;
    D_08AAF100[13] = 0.0f;
    D_08AAF100[14] = 2.0f * znear * zfar * d;
    D_08AAF100[15] = 0.0f;
    Gfx_SetProjectionMatrix(D_08AAF100);
}
}
