typedef unsigned int size_t;
extern "C" {
struct Script;
extern int D_08A2B958;
void *func_08961778(void);
int func_088F5C2C(void *, int);
Script *func_0896852C(void);
void *func_088E1AAC(size_t, int);
void func_0882A3C8(void *, int);
Script *__vec_new(int, int, int, void (*)(void));
void Script_Init(void);
}
struct Script { int state, f4, f8, fC; int v[13]; char *base; int w[35]; Script *owner; int x[2]; };
struct SD { int state, f4, f8, fC; int v[13]; char *base; int w[35]; void *owner; int x[2]; };
extern "C" Script *func_0898854C(char *, int, int, void (*)(void), int);
struct A { char p[0x100]; SD main; char q[0x80]; int flags; int f264, f268, f26C; int v[13]; char *base; int f2A8[12]; int n; Script *subs; int w2[21]; SD *owner; int x[2]; char r[0x5FC]; int *f93C; char r2[0x1288]; int id; char r3[0x16]; unsigned char pooled; };
inline Script *PoolA(A *s) { Script *r = 0; int n = s->n; int p = (int)func_088E1AAC(n * 0xE0 + D_08A2B958, 1);  if (p) { int zd = D_08A2B958; r = func_0898854C((char *)(p + zd), n, 0xE0, Script_Init, 0); } return r; }
extern "C" void func_0882A1A0(A *s)
{
    bool ok = false;
    int id = s->id, none = -1;
    SD *xev = (SD *)&s->flags;
    if (id != none && func_08961778() && func_088F5C2C(func_08961778(), s->id)) {
        *xev = *(SD *)func_0896852C();
        int *base = 0;
        base = (int *)s->base;
        s->f93C = (int *)((char *)base + base[s->id + 2]);
        ok = true;
    }
    if (!ok) {
        *xev = s->main;
        s->f93C = (int *)(s->base + *s->f93C);
    }
    s->f26C = 0;
    s->owner = xev;
    s->n = 1;
    if (s->pooled)
        s->subs = PoolA(s);
    else
        s->subs = __vec_new(0, s->n, 0xE0, Script_Init);
    for (int i = 0; i < s->n; i++) {
        s->subs[i].owner = (Script *)xev;
        s->subs[i].base = s->base;
    }
    s->flags |= 0x40;
    s->flags |= 0x20;
    s->flags |= 2;
    func_0882A3C8(s, 0);
}
