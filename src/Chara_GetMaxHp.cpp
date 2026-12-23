#include "game/actor.h"

struct P { char pad[0x14]; short h; char p[0x48 - 0x16]; int w50; int w54; };

extern "C" int Chara_GetKind(struct Actor *);
extern "C" int Chara_GetMaxHp(struct Actor *s){ int r = -1; if (s->data) { switch (Chara_GetKind(s)) { case 1: r = ((struct P *)s->data)->w50; break; case 2: r = ((struct P *)s->data)->w50; break; } } return r; }
