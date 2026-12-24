struct PMF { short d; short i; void *f; };
struct S { char pad[0x8EC]; char m[0x10]; int st; };
extern "C" char s_pack_equip[1];
extern "C" struct PMF Equip_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void Task_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void Task_SetState(void *, const struct PMF *, bool);
extern "C" void EquipMenu_LoadPack(struct S *s){ switch (s->st) { case 0: Pak_Request(s_pack_equip, 0, -1, 0, 0); Task_SetPhase(s->m, 1); break; case 1: if (!Pak_PendingCount()) Task_SetState(s->m, &Equip_LoadAssets_method, false); break; } }
