struct PMF { short d; short i; void *f; };
struct S { char pad[0xF8C]; char m[0x10]; int st; };
extern "C" char D_089BAD94[1];
extern "C" struct PMF D_089BACE8;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void func_089A40F0(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void func_089A40B0(void *, const struct PMF *, bool);
extern "C" void StatusMenu_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(D_089BAD94, 0, -1, 0, 0); func_089A40F0(s->m, 1); break; case 1: if (!Pak_PendingCount()) func_089A40B0(s->m, &D_089BACE8, false); break; } }
