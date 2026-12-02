/* 0x088C5820 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S { char pad[0x4C]; int a; int b; };
extern "C" char D_089BC270[1];
extern "C" void func_08893FE4(int);
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_088C5820(struct S *s){ s->a = 0; s->b = 10; func_08893FE4(0); func_0890DC54(D_089BC270, 0, -1, 0, 0); }

