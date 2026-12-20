struct P { char pad[0x14]; short h; char p[0x48 - 0x16]; int w50; int w54; };
struct S { char pad[0x1B8C]; struct P *p; };
extern "C" int Chara_GetKind(struct S *);
extern "C" int Chara_GetMaxHp(struct S *s){ int r = -1; if (s->p) { switch (Chara_GetKind(s)) { case 1: r = s->p->w50; break; case 2: r = s->p->w50; break; } } return r; }
