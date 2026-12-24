struct PMF { short d; short i; void *f; };
struct S { char pad[0x85C]; char m[0x10]; int st; };
extern "C" char s_pack_optionmenu[1];
extern "C" struct PMF OptionMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void OptionMenu_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void OptionMenu_SetState(void *, const struct PMF *, bool);
extern "C" void OptionMenu_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(s_pack_optionmenu, 0, -1, 0, 0); OptionMenu_SetPhase(s->m, 1); break; case 1: if (!Pak_PendingCount()) OptionMenu_SetState(s->m, &OptionMenu_LoadAssets_method, false); break; } }
