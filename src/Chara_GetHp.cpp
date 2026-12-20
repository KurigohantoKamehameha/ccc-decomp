struct P { char pad[0x12]; short h; char p[(0x50 - 0x16) - 8]; int w50; int w54; };
struct S { char pad[0x1B8C]; struct P *p; };
extern "C" int Chara_GetKind(struct S *);
extern "C" int Chara_GetHp(struct S *s){ int r = -1; if (s->p) { switch (Chara_GetKind(s)) { case 0: r = s->p->h; break; case 1: r = s->p->w54; break; case 2: r = s->p->w54; break; } } return r; }
