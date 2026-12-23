typedef struct E { char p[0x2C]; int id; char q[0x3C - 0x30]; } E;
typedef struct T { char p[0x14]; E *tab; } T;
typedef struct A { char p[24]; } A;
typedef struct O { char p[4]; T *t; char q[0x140 - 8]; A *arr; } O;
int func_088F0E1C(A *, int, int);
int func_088F0F04(A *, int);
int Model_EmitTextureImage(O *o, int v, int idx)
{
    E *e = &o->t->tab[idx];
    if (e->id != -1) {
        v = func_088F0E1C(&o->arr[e->id], v, 0);
        v = func_088F0F04(&o->arr[e->id], v);
    }
    return v;
}
