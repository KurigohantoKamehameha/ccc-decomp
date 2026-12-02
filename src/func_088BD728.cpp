/* 0x088BD728 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S { char pad[0x4C]; int a; int b; };
extern "C" char D_089BB9D8[1];
extern "C" void func_08893FE4(int);
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_088BD728(struct S *s){ s->a = 0; s->b = 10; func_08893FE4(0); func_0890DC54(D_089BB9D8, 0, -1, 0, 0); }
