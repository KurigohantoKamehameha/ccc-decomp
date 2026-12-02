struct E { int a, b; }; extern int D_08AF0D54; void criCs_Enter(int); void criCs_Leave(int); struct E* func_08974394(int);
int func_08974404(int id){ struct E* e; int r = 0; criCs_Enter(D_08AF0D54); e = func_08974394(id); if (e) r = e->b; criCs_Leave(D_08AF0D54); return r; }
