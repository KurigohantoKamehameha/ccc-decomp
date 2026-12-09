void sceVfpuMemcpy(void *, const void *, int);
float *func_0893F978(char **p, float *out){ float m[16]; sceVfpuMemcpy(out, *p + 0x40, 0x40); sceVfpuMemcpy(out, m, 0x40); out[0] = 1.0f; out[5] = 1.0f; out[10] = 1.0f; return out; }
