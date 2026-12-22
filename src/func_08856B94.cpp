extern "C" { void Layout_PlayMotion(void *, int, int, int); void Layout_Update(void *); }
struct Side { int cmd[6]; int f18[6]; unsigned char used[6]; char p[0xD6]; int Count() const { int n = 0; for (int i = 0; i < 6; i++) if (!used[i]) n++; return n; } };
struct Battle { char p[0x104]; Side side[2]; int C(int k) const { const Side *s = &side[k]; int n = 0; for (int i = 0; i < 6; i++) if (!s->used[i]) n++; return n; } };
struct S { char p[0x740]; int kind; unsigned char b744; char q[0xAB]; unsigned char b7F0; char r[0x23]; unsigned char b814; int count; void Rs(int n) { count = n; f81C = -1; for (int i = 0; i < 6; i++) f820[i] = 0; } void Rt() { f81C = -1; for (int i = 0; i < 6; i++) f820[i] = 0; } void Ru(int v) { f81C = v; for (int i = 0; i < 6; i++) f820[i] = 0; } void Put(int n) { count = n; f81C = -1; } int f81C, f820[6]; unsigned char b838; char t[0xCF]; unsigned char b908; };
extern "C" { Battle *Battle_Get(void); void func_08835A14(Battle *); }
extern "C" void func_08856B94(S *s, int kind, unsigned char a, unsigned char skip, unsigned char on)
{
    Battle *b = Battle_Get();
    if (b) {
        s->b814 = 0;
        s->b7F0 = !on;
        if (kind == 0 || kind == 1 || kind == 4) {
            Side *sd = b->side;
            s->count = sd[1].Count();
            s->f81C = -1;
            for (int i = 0; i < 6; i++)
                s->f820[i] = 0;
            s->b838 = s->count > 0;
            if (!s->b838 && !s->b7F0) {
                s->b7F0 = 1;
                func_08835A14(b);
            }
        }
        if (kind == 4) {
            s->b814 = 1;
            return;
        }
        s->kind = kind;
        switch (kind) {
        case -1:
            s->b744 = 0;
            break;
        case 0:
            Layout_PlayMotion(s, 5, a, skip);
            break;
        case 1:
            Layout_PlayMotion(s, 8, a, skip);
            break;
        case 2:
            Layout_PlayMotion(s, 2, a, skip);
            if (skip)
                Layout_Update(s);
            break;
        case 3:
            Layout_PlayMotion(s, 3, a, skip);
            s->b908 = 1;
            break;
        }
        s->b744 = 1;
        s->b814 = 1;
    }
}
