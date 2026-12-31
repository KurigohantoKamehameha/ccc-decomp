#include "game/ref.h"

struct B { int a, b, c, d, e, f, g, h, i; };
struct L { REF(struct L) next; char t; REF(struct B) b; };
extern "C" REF(struct L) D_08A2B96C;
extern "C" void EhStack_PushArrayAlloc(struct L *l, struct B *b, int e){ l->next = D_08A2B96C; D_08A2B96C = l; l->t = 4; l->b = b; b->a = 0; b->b = 0; b->c = 0; b->d = 0; b->e = e; b->f = 0; b->g = 0; b->h = 0; b->i = 0; }
