/* 0x08804688 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E { int a; int b; char pad[0xB8 - 8]; };
struct Tb { int n; E *e; };
extern "C" Tb *D_08AF5E10;
extern "C" E *func_08804688(int a, int b){ for (int i = 0; i < D_08AF5E10->n; i++) { if (D_08AF5E10->e[i].a == a && D_08AF5E10->e[i].b == b) return &D_08AF5E10->e[i]; } return 0; }

