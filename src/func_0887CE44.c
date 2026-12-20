typedef struct D { int d[0x5EC / 4]; } D;
typedef struct O { char pad[0x1320]; D d; char pad2[0x192C - 0x1320 - 0x5EC]; char f192C[4]; } O;
void *func_0887D654(O *, void *);
D *func_0887C3AC(void *);
void InfoMatrix_InitGroups(void *, void *, D *);
void InfoMatrixEx_UpdateSurface(O *, void *);
void func_0887CE44(O *o, void *a)
{
    D *d = func_0887C3AC(func_0887D654(o, a));
    if (d)
        o->d = *d;
    InfoMatrix_InitGroups(o->f192C, a, &o->d);
    InfoMatrixEx_UpdateSurface(o, a);
}
