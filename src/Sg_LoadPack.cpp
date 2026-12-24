struct PMF { short d; short i; void *f; };
struct S { char pad[0x230]; char m[0x10]; int st; };
extern "C" char D_089B9968[1];
extern "C" struct PMF Sg_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void Sg_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void Sg_SetState(void *, const struct PMF *, bool);
extern "C" void Sg_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(D_089B9968, 0, -1, 0, 0); Sg_SetPhase(s->m, 1); break; case 1: if (!Pak_PendingCount()) Sg_SetState(s->m, &Sg_LoadAssets_method, false); break; } }
