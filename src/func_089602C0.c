typedef struct Key { char p[0x1E0]; int v; char q[0x6A4 - 0x1E4]; } Key;
typedef struct Own { char p[0x10]; Key k[1]; } Own;
typedef struct Own6 { char p[0x6B4]; int last; } Own6;
typedef struct P { char p0[8]; Own *o; char pC[0x188 - 0xC]; int cur; int end; int idx; int n; } P;
extern void func_0896021C(P *, int);
void func_089602C0(P *p, int n)
{
    Own *o = p->o;
    if (o) {
        if (n == 0) {
            func_0896021C(p, ((Own6 *)o)->last);
            return;
        }
        p->idx = 0;
        p->n = n;
        { Key *k = o->k; p->cur = k->v; }
        p->end = ((Own6 *)o)->last;
    }
}
