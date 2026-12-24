struct PMF { short d; short i; void *f; };
struct S { char pad[0x100]; char m[0x10]; int st; };
extern "C" char s_pack_gallery[1];
extern "C" struct PMF Gallery_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void Gallery_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void Gallery_SetState(void *, const struct PMF *, bool);
extern "C" void Gallery_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(s_pack_gallery, 0, -1, 0, 0); Gallery_SetPhase(s->m, 1); break; case 1: if (!Pak_PendingCount()) Gallery_SetState(s->m, &Gallery_LoadAssets_method, false); break; } }
