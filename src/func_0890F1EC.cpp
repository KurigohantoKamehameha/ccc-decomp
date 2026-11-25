/* 0x0890F1EC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets the byte flag of both entries. */
struct E8 { int a; unsigned char b; char p[3]; };
struct O { char pad[0x20]; E8 e[2]; };
extern "C" void func_0890F1EC(O* o, unsigned char v){ int i; for (i = 0; i < 2; i++) o->e[i].b = v; }
