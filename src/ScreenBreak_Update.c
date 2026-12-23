typedef struct S { int on; signed char flags; char p[7]; unsigned char max; unsigned char hold; unsigned char cur; unsigned char mode; unsigned char total; } S;
extern S g_ScreenBreak;
void ScreenFx_Stop(void);
void ScreenBreak_UpdateQuads(void);
void ScreenBreak_UpdateShards(void);
void ScreenBreak_UpdateMatrices(void);
void ScreenBreak_Update(void)
{
    S *s = &g_ScreenBreak;
    signed char f = s->flags;
    if (!(f & 1) || !g_ScreenBreak.on) return;
    s->cur++; s->total++;
    if (s->max < s->cur || (f & 0x10)) { ScreenFx_Stop(); return; }
    if (s->hold < s->cur) {
        s->flags = f | 4;
        if (!(s->flags & 8)) s->cur--;
    }
    switch (s->mode) {
    case 0: ScreenBreak_UpdateQuads(); break;
    case 1: ScreenBreak_UpdateShards(); break;
    }
    ScreenBreak_UpdateMatrices();
}
