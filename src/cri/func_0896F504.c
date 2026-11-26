/* 0x0896F504 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern int D_08AF0D54, D_08AF0D58, D_08AF0D5C, D_08AF0D60; extern char D_08AF0FD4[1], D_08AF101C[1], D_08AF1064[1], D_08AF10AC[1]; int criCs_Create(void*, int); void func_0896F450(void);
int func_0896F504(void){ D_08AF0D54 = criCs_Create(D_08AF0FD4, 0x48); D_08AF0D58 = criCs_Create(D_08AF101C, 0x48); D_08AF0D5C = criCs_Create(D_08AF1064, 0x48); D_08AF0D60 = criCs_Create(D_08AF10AC, 0x48); if (D_08AF0D54 == 0 || D_08AF0D58 == 0 || D_08AF0D5C == 0 || D_08AF0D60 == 0) { func_0896F450(); return -1; } return 0; }
