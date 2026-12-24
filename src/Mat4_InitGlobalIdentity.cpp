extern "C" {
extern float g_IdentityMatrix[16];
float *Mat4_Set(float *, float, float, float, float, float, float, float, float, float, float, float, float, float,
    float, float, float);

void Mat4_InitGlobalIdentity(void)
{
    Mat4_Set(g_IdentityMatrix, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f);
}
}
