typedef struct E { char p[0x2C]; int id; char q[0x3C - 0x30]; } E;
typedef struct T { char p[0x14]; E *tab; } T;
typedef struct A { char p[24]; } A;
typedef struct O { char p[4]; T *t; char q[0x140 - 8]; A *arr; } O;
int TexRef_WriteImageCmds(A *, int, int);
int TexRef_WriteClutCmds(A *, int);
int Model_EmitTextureImage(O *o, int v, int idx)
{
    E *e = &o->t->tab[idx];
    if (e->id != -1) {
        v = TexRef_WriteImageCmds(&o->arr[e->id], v, 0);
        v = TexRef_WriteClutCmds(&o->arr[e->id], v);
    }
    return v;
}
