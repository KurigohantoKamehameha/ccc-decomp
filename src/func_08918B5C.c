int sceKernelDeleteMutex(int);
int func_08918B5C(int *m){ int r = 0; if (m[0] > 0) { sceKernelDeleteMutex(m[0]); m[0] = 0; } m[1] = 0; return r; }
