extern "C" {
extern float g_ProjectionMatrix[16];
void sceVfpuMemcpy(void *, const void *, int);
void sceGuSetMatrix(int, const float *);

void Gfx_SetProjectionMatrix(const float *m)
{
    sceVfpuMemcpy(g_ProjectionMatrix, m, 0x40);
    sceGuSetMatrix(0, m);
}
}
