typedef struct S { int on; signed char flags; char p[7]; unsigned char max; unsigned char hold; unsigned char cur; unsigned char mode; unsigned char total; } S;
extern S D_08B6C970;
void func_0894E608(void);
void func_0894E624(void);
void func_089523CC(void);
void func_0894E474(void);
void func_0894E4C8(void)
{
    S *s = &D_08B6C970;
    signed char f = s->flags;
    if (!(f & 1) || !D_08B6C970.on) return;
    s->cur++; s->total++;
    if (s->max < s->cur || (f & 0x10)) { func_0894E608(); return; }
    if (s->hold < s->cur) {
        s->flags = f | 4;
        if (!(s->flags & 8)) s->cur--;
    }
    switch (s->mode) {
    case 0: func_0894E624(); break;
    case 1: func_089523CC(); break;
    }
    func_0894E474();
}
