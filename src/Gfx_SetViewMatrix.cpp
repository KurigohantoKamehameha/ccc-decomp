extern "C" {
extern float g_ViewMatrix[16];
void sceVfpuMemcpy(void *, const void *, int);
void sceGuSetMatrix(int, const float *);

void Gfx_SetViewMatrix(const float *m)
{
    sceVfpuMemcpy(g_ViewMatrix, m, 0x40);
    sceGuSetMatrix(1, m);
}
}
