extern char D_08A243A8[1]; void func_08984A78(int, const char*, int); int func_08984BB0(int, int);
int func_0897F07C(int n, int* out){ int dummy; if (out == 0) out = &dummy; *out = -1; if (n < 0) { func_08984A78(0, D_08A243A8, -2); return -2; } if (n == 0) *out = 0; else *out = func_08984BB0(0x30, n); return 0; }
