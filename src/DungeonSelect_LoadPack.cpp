struct PMF { short d; short i; void *f; };
struct S { char pad[0x110]; char m[0x10]; int st; };
extern "C" char D_089BC8C8[1];
extern "C" struct PMF D_089BC780;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void DungeonSelect_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void DungeonSelect_SetState(void *, const struct PMF *, bool);
extern "C" void DungeonSelect_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(D_089BC8C8, 0, -1, 0, 0); DungeonSelect_SetPhase(s->m, 1); break; case 1: if (!Pak_PendingCount()) DungeonSelect_SetState(s->m, &D_089BC780, false); break; } }
