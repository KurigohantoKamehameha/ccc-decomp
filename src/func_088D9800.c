typedef struct E { int id; int a; int b; } E;
typedef struct X { char p[0x1C0]; void *list; } X;
int func_088D6788(void *);
E *func_088D6800(void *, int);
void func_088D6848(void *);
int Actor_FindById(int);
void func_0882220C(int, int, int, float);
void func_088D9800(X *x)
{
    int i;
    if (func_088D6788(x->list) > 0) {
        for (i = 0; i < func_088D6788(x->list); i++) {
            E *e = func_088D6800(x->list, i);
            int h;
            if (e->id < 0) continue;
            h = Actor_FindById(e->id);
            if (h == 0) continue;
            func_0882220C(h, e->a, e->b, 0.0f);
        }
        func_088D6848(x->list);
    }
}
