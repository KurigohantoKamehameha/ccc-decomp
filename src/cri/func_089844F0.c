/* 0x089844F0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int strlen(int);
int strcpy(int, int);
void* func_089844F0(int p0, int p1, int p2){ int r0 = strlen((p2 + 0)); if (((unsigned int)r0 < (unsigned int)(p1 + 0)) == 0) { return (void*)((0 + 0) + 0); } int r1 = strcpy(((p0 + 0) + 0), ((p2 + 0) + 0)); return (void*)((r1 + 0) + 0); }
