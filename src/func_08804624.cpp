/* 0x08804624 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E { int a; int b; char pad[0xE4 - 8]; };
struct Tb { int n; E *e; };
extern "C" Tb *D_08AF5E0C;
extern "C" E *func_08804624(int a, int b){ for (int i = 0; i < D_08AF5E0C->n; i++) { if (D_08AF5E0C->e[i].a == a && D_08AF5E0C->e[i].b == b) return &D_08AF5E0C->e[i]; } return 0; }
