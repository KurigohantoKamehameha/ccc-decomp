struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
struct Unit { int *f0; Unit *f4; char _0[0xC]; int f14; char _1[0x18]; V f30; char _2[0x90]; V fD0; };
struct Ls { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct Battle { char _0[0xF4]; Ls l; };
struct Cam { char _0[0x330]; V f330, f340; };
extern "C" { extern Cam *D_08A27468; Battle *Battle_Get(void); V *Actor_BackupPos(int *); }
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" int func_0884206C(Unit *s, int k, V *o)
{
    V *pa;
    int r = 0;
    V c;
    V *pc = &c;
    switch (k)
    {
    case 0:
        break;
    case 1:
        {
            Unit *u = s->f4;
            if (u)
            {
                V t(u->f30);
                *o = t;
                r = 1;
            }
            break;
        }
    case 2:
        {
            int j = -1;
            Battle *b = Battle_Get();
            if (b)
            {
                int e = s->f14;
                if (e == 0 && b->l.At(2))
                    j = 2;
                else
                    if (e == 1 && b->l.At(3))
                        j = 3;
                    else
                        if (2 == e && b->l.At(0))
                            j = 0;
                        else
                            if (e == 3 && b->l.At(1))
                                j = 1;
            }
            if (j != -1)
            {
                Unit *u;
                u = b->l.At(j);
                V t(u->f30);
                *o = t;
                r = 1;
            }
            break;
        }
    case 3:
        *o = s->fD0;
        r = 1;
        break;
    case 4:
        {
            Unit *w = s;
            V *q = Actor_BackupPos(s->f0);
            V a(*q);
            pa = &a;
            V b(w->f30);
            V *pb = &b;
            if (!(a.x == b.x && a.y == b.y && a.z == b.z))
            {
                *o = b;
                r = 1;
            }
            break;
        }
    case 5:
        Copy(c, D_08A27468->f340);
        *o = c;
        r = 1;
        break;
    case 6:
        Copy(c, D_08A27468->f330);
        *o = c;
        r = 1;
        break;
    }
    return r;
}
