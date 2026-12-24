struct PMF { short d; short i; void *f; };
struct S { char pad[0xA8C]; char m[0x10]; int st; };
extern "C" char s_pack_itemmenu[1];
extern "C" struct PMF ItemMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void ItemMenu_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void ItemMenu_SetState(void *, const struct PMF *, bool);
extern "C" void ItemMenu_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(s_pack_itemmenu, 0, -1, 0, 0); ItemMenu_SetPhase(s->m, 1); break; case 1: if (!Pak_PendingCount()) ItemMenu_SetState(s->m, &ItemMenu_LoadAssets_method, false); break; } }
