extern "C" {
void Model_GetWorldMatrixById(int, int, float *);
void sceVfpuMemcpy(void *, const void *, int);

float *Bone_GetRotation(int *p, float *out, int a)
{
    float m[16];
    Model_GetWorldMatrixById(*p, a, m);
    sceVfpuMemcpy(out, m, 0x40);
    out[0] = 1.0f;
    out[5] = 1.0f;
    out[10] = 1.0f;
    return out;
}
}
