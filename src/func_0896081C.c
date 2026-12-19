typedef struct Sub { unsigned int flags; char p4[0x144 - 4]; unsigned char alpha; } Sub;
typedef struct E {
    unsigned int flags;
    char p4[0xC];
    Sub sub;
    char p[0x6A0 - 0x10 - sizeof(Sub)];
    int active;
    int max;
    int cnt;
    float a;
    float b;
    char p6B4[0x6C0 - 0x6B4];
} E;
typedef struct Z { unsigned int *f0; char p4[0x6C]; char f70[4]; } Z;
typedef struct X { Z **list; char p4[4]; int f8; } X;
typedef struct S { char p0[8]; E *e; X *x; char p10[0xEC - 0x10]; int fEC; int fF0; } S;
typedef struct G { int f0; } G;
extern G g_GameState;
void func_08965E58(void);
int func_088F5A40(int);
void func_088E3C8C(void *);
void func_088FBCA8(Sub *);
void func_0896081C(S *s)
{
    int i;
    if (g_GameState.f0) return;
    func_08965E58();
    if (s->x) {
        int n = func_088F5A40(s->x->f8);
        Z **list = s->x->list;
        int j;
        for (j = 0; j < n; j++) {
            Z *z = list[j];
            if (z && z->f0 && (*z->f0 & 0x1000)) func_088E3C8C(z->f70);
        }
    }
    for (i = 0; i < 5; i++) {
        if (!(s->e[i].flags & 1) || (s->e[i].flags & 0x20)) continue;
        if (s->e[i].active) {
            float v;
            s->e[i].cnt++;
            if (s->e[i].cnt < s->e[i].max) v = s->e[i].a + (s->e[i].b - s->e[i].a) / s->e[i].max * s->e[i].cnt;
            else v = s->e[i].b;
            {
                Sub *sub = &s->e[i].sub;
                sub->flags |= 0x40;
                sub->alpha = v * 255.0f;
            }
        }
        func_088FBCA8(&s->e[i].sub);
    }
    if (!g_GameState.f0) s->fEC += s->fF0;
}
