typedef struct L { char p[0x60]; } L;
typedef struct O { L l[3]; } O;
extern void func_088B8848(L *, int);
void func_0888CD04(O *o, int v)
{
    int i;
    for (i = 0; i < 3; i++) func_088B8848(&o->l[i], v);
}
