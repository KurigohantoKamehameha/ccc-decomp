struct S2;
struct S1;
struct S2 { char pad0[0x1C]; unsigned short f1C; };
struct S1 { char pad0[0x160]; int f160; int f164; };
extern "C" int EffectLists_GetCurrent();
extern "C" S1* EffectList_New(int, int, int, S2*, int);
extern "C" void* EffectLists_NewEffect(int p0, int p1, S2* p2, int p3){ int r0 = EffectLists_GetCurrent(); S1* r1 = EffectList_New(r0, p0, p1, p2, p3); if (r1 == 0) { return r1; } r1->f160 = -1; r1->f164 = -1; p2->f1C = (p2->f1C + 1); return r1; }
