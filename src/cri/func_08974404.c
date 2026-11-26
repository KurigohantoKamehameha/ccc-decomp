/* 0x08974404 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct E { int a, b; }; extern int D_08AF0D54; void criCs_Enter(int); void criCs_Leave(int); struct E* func_08974394(int);
int func_08974404(int id){ struct E* e; int r = 0; criCs_Enter(D_08AF0D54); e = func_08974394(id); if (e) r = e->b; criCs_Leave(D_08AF0D54); return r; }
