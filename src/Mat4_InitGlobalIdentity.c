extern float D_08B64E10[16];
float *Mat4_Set(float *, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
void Mat4_InitGlobalIdentity(void){ Mat4_Set(D_08B64E10, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f); }
