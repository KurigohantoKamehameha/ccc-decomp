struct K { int k; };
struct S { char pad[0x244]; K sub; };
extern "C" int Sg_IsUnlocked(S *, int);
extern "C" int Sg_GetSelectedUnlockedIndex(S *s){ K *p = &s->sub; unsigned k = p->k; if ((int)k < 0) return 9; unsigned n = 0; for (int i = 0; i < 9; i++) { if (Sg_IsUnlocked(s, i)) { if (n == k) return i; n++; } } return 9; }
