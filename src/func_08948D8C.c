typedef struct M { float m[16]; } M;
typedef struct V3 { float x, y, z; } V3;
typedef struct E { char p[0xD4]; signed char flags; } E;
typedef struct D { unsigned char c[4]; } D;
typedef struct O { char p[0x30]; V3 pos; } O;
typedef struct A { char p[0x23E]; short id; } A;
D *func_0894D8E0(short);
M *func_089407B4(M *);
void func_08946EA0(V3 *, V3 *, M *);
void func_08941748(E *, float, unsigned char *);
V3 *func_08998788(V3 *, float, float, float);
int func_08948D8C(A *a, E *e, O *o, float *out)
{
    M m;
    if ((e->flags & 0x40) || (e->flags & 0x80)) {
        D *d = func_0894D8E0(a->id);
        V3 v;
        v.x = o->pos.x;
        v.y = o->pos.y;
        v.z = o->pos.z;
        func_08946EA0(&v, &v, func_089407B4(&m));
        func_08941748(e, v.z, &d->c[3]);
        if (!d->c[3]) return 0;
        if (out) *out = v.z;
    } else if (out) {
        V3 t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        func_08998788(&t, x, y, z);
        func_08946EA0(&t, &t, func_089407B4(&m));
        *out = t.z;
    }
    return 1;
}
