struct P { int f0; };
struct Sub { struct P *p; };
struct O { char p[0x54]; int f54; char q[0xF4 - 0x58]; struct Sub fF4; };
extern unsigned char g_PlayerHouguStarted;
int Chara_GetSkill(int, int, int, void *);
unsigned char Battle_PlayerCanUseHougu(struct O *o)
{
    int r;
    g_PlayerHouguStarted = 0;
    r = 0;
    if (o->f54 & 0x2000) {
        struct Sub *s = &o->fF4;
        if (Chara_GetSkill(s->p->f0, 10, 1, 0) != -1) r = 1;
    }
    return r;
}
