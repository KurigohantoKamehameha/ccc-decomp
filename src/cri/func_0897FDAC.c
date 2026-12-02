extern char D_08A24728[1]; void func_08984A78(int, const char*, int); struct S { char p[144]; int st; char q[24]; signed char fl; };
int func_0897FDAC(struct S* s, int* out){ int dummy; int v; int bad; if (out == 0) out = &dummy; *out = 3; bad = s == 0; if (bad) { func_08984A78(0, D_08A24728, -2); return -2; } v = s->st; if ((v == 2 || v == 3) && s->fl != 0) v = 0; *out = v; return 0; }
