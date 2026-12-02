struct E { int v[8]; }; extern struct E D_08A2B6DC[1]; extern char D_08A215E0[1]; void func_08984A78(int, const char*, int);
int func_0896E9B4(unsigned int i, struct E e){ if (i >= 8) { func_08984A78(0, D_08A215E0, -2); return -2; } D_08A2B6DC[i] = e; return 0; }
