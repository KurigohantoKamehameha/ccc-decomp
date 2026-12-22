struct Unit { int f0; char p[0x14]; int f18; char q[0x1358]; int f1374; };
struct Units { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct Battle { char p[0xF0]; int fF0; Units l; char q[0x2D0]; unsigned char f3D4, f3D5; int f3D8[2]; void *hud; };
extern "C" {
extern void *g_Sound;
bool func_0884EEFC(Battle *, int, bool);
int func_088337A4(int);
int func_0886D084(Unit *);
int func_088337EC(int, int);
int func_08833854(int, int);
void func_08841760(Unit *, int);
int Chara_GetMaxHp(int);
void func_08826D0C(int, int);
void func_08857ABC(void *, const char *, int);
void func_08857E60(void *);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
}
inline void Se(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" bool func_0884F118(Battle *b, bool quick)
{
    Unit*w;
    int who;
    int n = 0;
    bool up = 0;
    Units *lp = &b->l;
    int i = 0;
    Units &l = *lp;
    while (1 >= i)
    {
        if (func_0884EEFC(b, i, quick))
        {
            n++;
            if (!quick && i == 1 && 1 == n)
            {
                w = l.At(i);
                int v = func_088337A4(w->f18);
                if (v != -1)
                {
                    Unit *u = l.At(i);
                    if (u)
                    {
                        up = func_088337EC(func_0886D084(u), u->f18) < (func_08833854(func_0886D084(u), v + 1));
                    }
                }
            }
        }
        i++;
    }
    if (!quick)
    {
        who = -1;
        if (b->f3D4 && b->f3D5)
        {
        }
        else
            if (b->f3D4 && n == 1)
            {
                who = 0;
                l.u[0]->f1374 = 1;
            }
            else
                if (b->f3D5 && n == 1)
                {
                    who = 1;
                    l.u[1]->f1374 = 1;
                }
                else
                    if (2 <= n)
                    {
                        func_08841760(l.u[1], 0);
                        l.u[1]->f1374 = 1;
                    }
        if (who != -1 && (who == 0 || who == 1))
        {
            Unit *u = l.At(who);
            int hp = Chara_GetMaxHp(u->f0);
            hp = (int)((hp * b->f3D8[who]) / 100.0f);
            func_08826D0C(u->f0, hp);
        }
    }
    bool q_any = n > 0;
    if (!quick && q_any)
    {
        b->fF0 |= 1;
        if (up)
        {
            func_08857ABC(b->hud, 0, 0);
            func_08857E60(b->hud);
            Se(0x4C, 1);
        }
    }
    return q_any;
}
