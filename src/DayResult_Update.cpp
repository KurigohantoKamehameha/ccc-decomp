struct Mob { int f0; void *l; };
union Color { int v; unsigned char b[4]; };
struct S { char p[72]; Mob *f48; char q[164 - 76]; int fA4, fA8, fAC, fB0; };
extern "C" { extern const char *D_08A294B4[2]; extern const char *D_08A294BC; extern const char D_089BC64C[], D_089BC65C[], D_089BC66C[], D_089BC67C[]; void DayResult_UpdateAnimation(S *); void DayResult_UpdateClose(S *); void func_088E6D64(Mob *); void func_088E48E4(void *, int, int, int); int Mob_FindPart(void *, const char *); Color Mob_GetPartColor(void *, int); void Mob_SetPartColor(void *, int, int); int func_08806B38(int); int DayResult_GetStatColor(S *, int); int DayResult_GetCharaFaces(S *, int, int); }
extern "C" void DayResult_Update(S *s)
{
    if (s->fB0) { s->fB0--; return; }
    if (s->fA8 != -1) { s->fA4 = s->fA8; s->fA8 = -1; }
    switch (s->fA4) {
    case 1: DayResult_UpdateAnimation(s); break;
    case 2: DayResult_UpdateClose(s); break;
    }
    func_088E6D64(s->f48);
    func_088E48E4(s->f48->l, 0, 0, 0);
    for (int i = 0; i < 2; i++) {
        int p = Mob_FindPart(s->f48->l, D_08A294B4[i]);
        if (p != -1) {
            Color c; c = Mob_GetPartColor(s->f48->l, p);
            if (func_08806B38(i)) { c.b[0] = 0xFF; c.b[1] = 0xFF; c.b[2] = 0x8C; }
            else { c.b[0] = 0x96; c.b[1] = 0x96; c.b[2] = 0x96; }
            Mob_SetPartColor(s->f48->l, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(s, 0x34);
        int p = Mob_FindPart(s->f48->l, D_089BC64C);
        if (p != -1) {
            Color c; c = Mob_GetPartColor(s->f48->l, p);
            c.b[0] = col & 0xFF; c.b[1] = (col >> 8) & 0xFF; c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(s->f48->l, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(s, 0x35);
        int p = Mob_FindPart(s->f48->l, D_089BC65C);
        if (p != -1) {
            Color c; c = Mob_GetPartColor(s->f48->l, p);
            c.b[0] = col & 0xFF; c.b[1] = (col >> 8) & 0xFF; c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(s->f48->l, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(s, 0x32);
        int p = Mob_FindPart(s->f48->l, D_089BC66C);
        if (p != -1) {
            Color c; c = Mob_GetPartColor(s->f48->l, p);
            c.b[0] = col & 0xFF; c.b[1] = (col >> 8) & 0xFF; c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(s->f48->l, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(s, 0x33);
        int p = Mob_FindPart(s->f48->l, D_089BC67C);
        if (p != -1) {
            Color c; c = Mob_GetPartColor(s->f48->l, p);
            c.b[0] = col & 0xFF; c.b[1] = (col >> 8) & 0xFF; c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(s->f48->l, p, c.v);
        }
    }
    if (DayResult_GetCharaFaces(s, 0, 0)) {
        int p = Mob_FindPart(s->f48->l, D_08A294BC);
        if (p != -1) {
            Color c; c = Mob_GetPartColor(s->f48->l, p);
            c.b[0] = 0xFF; c.b[1] = 0xFF; c.b[2] = 0x8C;
            Mob_SetPartColor(s->f48->l, p, c.v);
        }
    }
}