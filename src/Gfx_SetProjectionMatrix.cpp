extern "C" {
extern float D_08AAF100[16]; void sceVfpuMemcpy(void*, const void*, int); void sceGuSetMatrix(int, const float*);
void Gfx_SetProjectionMatrix(const float* m){ sceVfpuMemcpy(D_08AAF100, m, 0x40); sceGuSetMatrix(0, m); }
}
