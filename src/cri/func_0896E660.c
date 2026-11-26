/* 0x0896E660 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern int D_08AF0D08; int func_08985954(void); void func_0896E770(void); void func_0896E7BC(void); void func_0896E6F4(int, int);
void func_0896E660(void){ D_08AF0D08++; if (func_08985954() != 0) func_0896E6F4(1, 0); func_0896E770(); if ((D_08AF0D08 & 0x3F) == 0) func_0896E6F4(0, 0); if ((D_08AF0D08 & 0x3F) == 0x20) func_0896E7BC(); }
