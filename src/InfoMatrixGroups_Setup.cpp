struct MenuGroups;
extern "C" int Flag_Get(int);

struct G {
    int f0[6], f18[6], f30[6];
    int lastFlag;
    int p4C[16];
    int f8C;
    int f90[96];
    int flagCount;
    char p214[0x14];
    signed char tbl[6][16];

    void Add(int k, int *b)
    {
        if (Flag_Get(f0[k]) && !Flag_Get(b[k])) {
            f18[k] = b[k];
            f8C++;
        }
        f30[k] = b[k];
    }

    void Copy(int k, int *n)
    {
        for (int i = 0; i < 16; i++) {
            int c = tbl[k][i];
            if (c < 0)
                break;
            f90[(*n)++] = c;
        }
    }
};

extern "C" {
int InfoMatPop_IndexToId(int);
int InfoMatPop_GetLastFlag(int, int *);
}

extern "C" void InfoMatrixGroups_Setup(MenuGroups *g, int *a, int *b, int id)
{
    ((G *)g)->f8C = 0;
    for (int i = 0; i < 6; i++)
        ((G *)g)->f0[i] = a[i];
    ((G *)g)->Add(0, b);
    ((G *)g)->Add(1, b);
    ((G *)g)->Add(2, b);
    ((G *)g)->Add(3, b);
    ((G *)g)->Add(4, b);
    ((G *)g)->Add(5, b);
    ((G *)g)->flagCount = 0;
    ((G *)g)->lastFlag = -1;
    if (InfoMatPop_GetLastFlag(InfoMatPop_IndexToId(id), &((G *)g)->lastFlag) && !Flag_Get(((G *)g)->lastFlag)) {
        ((G *)g)->Copy(0, &((G *)g)->flagCount);
        ((G *)g)->Copy(1, &((G *)g)->flagCount);
        ((G *)g)->Copy(2, &((G *)g)->flagCount);
        ((G *)g)->Copy(3, &((G *)g)->flagCount);
        ((G *)g)->Copy(4, &((G *)g)->flagCount);
        ((G *)g)->Copy(5, &((G *)g)->flagCount);
    }
}
