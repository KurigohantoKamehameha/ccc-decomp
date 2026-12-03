typedef struct E { char p[0x1B4]; float v; } E;
typedef struct O { char p[0xE0]; char list[4]; } O;
extern E *func_0894D2C0(void *);
extern E *func_0894D320(void *);

float func_08941D9C(O *o)
{
    float m = 0.0f;
    if (o) {
        void *l = o->list;
        E *e;
        for (e = func_0894D2C0(l); e; e = func_0894D320(l)) {
            if (!(e->v <= m)) m = e->v;
        }
    }
    return m;
}
