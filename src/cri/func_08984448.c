extern char D_08A24E10[1]; void func_08984A78(int, const char*, int); int sceKernelDeleteEventFlag(int);
void func_08984448(int* p){ if (p == 0) { func_08984A78(0, D_08A24E10, -2); return; } if (*p > 0) { sceKernelDeleteEventFlag(*p); *p = 0; } *p = 0; }
