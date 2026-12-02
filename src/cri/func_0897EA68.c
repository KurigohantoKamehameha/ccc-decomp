extern char D_08A2433C[1]; void func_08984A78(int, const char*, int); struct S { char p[0x1C]; unsigned f1C; long long f20; };
long long func_0897EA68(struct S* s){ int bad = s == 0; if (bad) { func_08984A78(0, D_08A2433C, -2); return -1; } return s->f20 + s->f1C; }
