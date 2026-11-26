/* 0x089786A8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern int D_08AF1458, D_08AF145C; extern char D_08A231AC[1]; void func_089848EC(int, const char*); void func_08978C08(void); void func_08984CA0(int);
void criFsIo_Finalize(void){ if (D_08AF1458 == 0) { func_089848EC(0, D_08A231AC); return; } func_08978C08(); if (D_08AF145C) { func_08984CA0(D_08AF145C); D_08AF145C = 0; } D_08AF1458 = 0; }
