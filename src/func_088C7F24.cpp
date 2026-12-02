/* 0x088C7F24 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S { char pad[0x4C]; int f4C; int f50; };
extern "C" void func_08893FE4(int); extern "C" char D_089BC3E0[1]; extern "C" void func_0890DC54(const char *, void *, int, void *, void *);
extern "C" void func_088C7F24(S *s){ s->f4C = 0; s->f50 = 0xA; func_08893FE4(1); func_0890DC54(D_089BC3E0, 0, -1, 0, 0); }
