struct PMF { int a; int b; };
extern "C" void *memset(void *, int, unsigned int);
struct O { struct PMF current; struct PMF previous; int phase; int selling, menuRow, f8, fC, scroll, row, quantity, itemCategory, itemId, f24; char list[0x30]; unsigned char f58, f59, f5A, f5B, f5C; };
extern "C" struct PMF D_089BA590;
extern "C" struct O *ShopState_Ctor(struct O *s){ s->current = D_089BA590; s->previous = D_089BA590; s->phase = 0; s->selling = 0; s->menuRow = 0; s->f8 = 0; s->fC = 0; s->scroll = 0; s->row = 0; s->quantity = 1; s->itemCategory = 0; s->itemId = 0; s->f24 = 0; s->f58 = 1; s->f59 = 0; s->f5A = 0; s->f5B = 0; s->f5C = 0; memset(s->list, 0, sizeof(s->list)); return s; }
