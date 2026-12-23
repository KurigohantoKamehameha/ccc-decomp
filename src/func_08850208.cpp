extern "C" {
struct Unit { char p[0x18]; int kind; };
struct Battle { char p[0x54]; int flags; char q[0x88]; int fE0, fE4; char r[0xC]; Unit *units[4]; char s[0x2C4]; unsigned char f3C8; char t[0x17]; int f3E0; };
extern void *D_08A27468, *g_Sound, *D_08A286B8;
void func_0885A5BC(int);
void func_0884EC6C(Battle *);
void RenderTask_DrawAll(int);
void func_0882C4F0(void *, int);
int func_0883CD00(void);
void func_0895C2A8(bool);
void BattleEvent_UpdateDisplay(Unit *, int);
void func_0894E438(void);
void Sound_PlaySeIndex(void *, int, int, int, int, int);
void func_08859150(void *);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
void func_08850208(Battle *b)
{
    int z = 0;
    if (b->fE4 == 5) {
        func_0885A5BC(b->f3E0);
        func_0884EC6C(b);
        RenderTask_DrawAll(b->fE0);
        func_0882C4F0(D_08A27468, 0);
        func_0895C2A8(func_0883CD00() == 0);
        int i = 0;
        for (; i < 4; i++) {
            bool iValue = At(b->units, i) != 0;
            if ((iValue) && (!(0x2000 & b->flags) || i == 0)) {
                int on = 1;
                int c = func_0883CD00();
                if ((*b->units) && (*b->units)->kind == 0x12 && c == 1)
                    on = 0;
                BattleEvent_UpdateDisplay(At(b->units, i), on);
            }
        }
        if (!b->f3C8 && !(b->flags & 0x2000)) {
            func_0894E438();
            b->f3C8 = 1;
            Sound_PlaySeIndex(g_Sound, 0x34, z, 0, 0x7F, 0x40);
        }
        func_08859150(D_08A286B8);
    }
}
}
