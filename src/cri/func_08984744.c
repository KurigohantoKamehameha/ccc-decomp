/* 0x08984744 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int sceKernelDeleteLwMutex(void*);
int func_08984668(int, int);
int func_08984744(int p0){ sceKernelDeleteLwMutex(((char*)p0 + 8)); int r1 = func_08984668(((p0 + 0) + 0), 40); return r1; }
