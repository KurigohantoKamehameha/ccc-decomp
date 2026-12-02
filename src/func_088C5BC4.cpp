/* 0x088C5BC4 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" int D_08A29AA0; extern "C" int func_08911E64(int, int, int, void *, int, int);
struct S { char pad[0x48]; int *p48; };
extern "C" void func_088C5BC4(S *s){ if (s->p48[8] == 0x1000) { int a = 0; func_08911E64(D_08A29AA0, 0x1FA, a, 0, 0x7F, 0x40); } }
