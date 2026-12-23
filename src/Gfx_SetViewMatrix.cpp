extern "C" {
extern float D_08AAF140[16]; void sceVfpuMemcpy(void*, const void*, int); void sceGuSetMatrix(int, const float*);
void Gfx_SetViewMatrix(const float* m){ sceVfpuMemcpy(D_08AAF140, m, 0x40); sceGuSetMatrix(1, m); }
}
