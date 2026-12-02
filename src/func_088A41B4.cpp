/* 0x088A41B4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct Q { int a; int b; };
extern "C" int func_088A438C(int); extern "C" char D_08A2E120[1]; extern "C" char D_089BA090[1];
extern "C" void func_0898D2BC(void *, int, int); extern "C" int func_0898C56C(char *, const char *, ...);
extern "C" char *func_088A41B4(Q *q){ int v = func_088A438C(q->a); if (v) { int b = q->b; if (b >= 0 && b < 4) { func_0898D2BC(D_08A2E120, 0, 0x80); func_0898C56C(D_08A2E120, D_089BA090, v, b); return D_08A2E120; } } return 0; }
