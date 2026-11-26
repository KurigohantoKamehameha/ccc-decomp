/* 0x089784E4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern int D_08AF143C, D_08AF1440; extern char D_08A230C4[1]; void func_089848EC(int, const char*); void func_08978304(int);
int criFsGroupLoader_Finalize(void){ if (D_08AF143C == 0) { func_089848EC(0, D_08A230C4); return -1; } if (D_08AF1440) { func_08978304(D_08AF1440); D_08AF1440 = 0; } D_08AF143C = 0; return 0; }
