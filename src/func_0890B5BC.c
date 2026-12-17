typedef struct P { int a; int b; char buf[0x200]; int c; unsigned char d; int e; unsigned char f; int g; char pad[0x80]; } P;
typedef struct C { int p[3]; } C;
typedef struct G { char p[0x4C]; void *f4C; } G;
typedef struct X { char p[0x29]; unsigned char f29; } X;
extern G *D_08A29B10;
extern char D_089BE620[], D_089BE61C[];
X *func_0890B188(void);
int func_08914714(G *);
void func_08805588(C *);
void func_088055E8(C *, const char *);
int *Chunk_Find(C *, int);
int sprintf(char *, const char *, ...);
void func_08914148(void *, P *);
void func_08805648(C *);
void func_0880559C(C *, int);
void *func_088E11BC(void);
void func_088E1298(void *, int);
int func_0890B5BC(int name, unsigned char off)
{
    X *x = func_0890B188();
    G *g = D_08A29B10;
    int r = 0;
    if (!func_08914714(g)) {
        x->f29 = off;
        r = 1;
        if (!off) {
            P p;
            C c;
            void *t;
            func_08805588(&c);
            t = g->f4C;
            p.a = 1;
            p.b = 0;
            p.d = 1;
            p.c = 0;
            p.f = 0;
            p.e = 2;
            p.g = 0;
            if (t && name) {
                func_088055E8(&c, D_089BE620);
                int *s = Chunk_Find(&c, name);
                sprintf(p.buf, D_089BE61C, s);
                func_08914148(t, &p);
                func_08805648(&c);
            }
            func_0880559C(&c, 2);
        } else {
            void *v = func_088E11BC();
            if (name) func_088E1298(v, 0);
        }
    }
    return r;
}
