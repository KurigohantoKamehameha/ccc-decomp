struct PMF { short d; short i; void *f; };
struct S { char pad[0x14C]; char m[0x10]; int st; };
extern "C" char D_089B8FA4[1];
extern "C" struct PMF SaveMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void SaveMenu_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void SaveMenu_SetState(void *, const struct PMF *, bool);
extern "C" void SaveMenu_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(D_089B8FA4, 0, -1, 0, 0); SaveMenu_SetPhase(s->m, 1); break; case 1: if (!Pak_PendingCount()) SaveMenu_SetState(s->m, &SaveMenu_LoadAssets_method, false); break; } }
