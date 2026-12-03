typedef struct O { char p[0x390]; void *slot[3]; } O;
extern int func_0883D9C8(O *, int);
extern void func_0884AAA8(void *, int);
void func_0883D65C(O *o)
{
    int i;
    int k;
    for (i = 1; i < 3; i++) {
        if (o->slot[i] && (k = func_0883D9C8(o, i != 1)) != -1) func_0884AAA8(o->slot[i], k);
    }
}
