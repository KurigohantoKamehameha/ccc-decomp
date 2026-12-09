struct V { float x, y, z; int w; };
struct V *func_088B8A24(int, int);
int func_088B7374(int a, int b, struct V *out){ struct V *p = func_088B8A24(a, b); if (p) { *out = *p; return 1; } return 0; }
