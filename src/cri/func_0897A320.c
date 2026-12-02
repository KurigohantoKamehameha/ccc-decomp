extern char D_08A237D4[1]; extern int D_08AF14AC[10]; void func_089848EC(int, const char*);
void func_0897A320(int v){ int i; for (i = 0; i < 10; i++) { if (D_08AF14AC[i] == 0) { D_08AF14AC[i] = v; break; } } if (i >= 10) func_089848EC(0, D_08A237D4); }
