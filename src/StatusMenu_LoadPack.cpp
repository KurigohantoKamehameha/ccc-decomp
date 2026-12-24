struct PMF { short d; short i; void *f; };
struct S { char pad[0xF8C]; char m[0x10]; int st; };
extern "C" char D_089BAD94[1];
extern "C" struct PMF StatusMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void StatusMenu_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void StatusMenu_SetState(void *, const struct PMF *, bool);
extern "C" void StatusMenu_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(D_089BAD94, 0, -1, 0, 0); StatusMenu_SetPhase(s->m, 1); break; case 1: if (!Pak_PendingCount()) StatusMenu_SetState(s->m, &StatusMenu_LoadAssets_method, false); break; } }
