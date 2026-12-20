typedef struct O { char p[0x390]; void *slot[3]; } O;
extern int func_0883D9C8(O *, int);
extern void FieldMap_RequestPak(void *, int);
void func_0883D65C(O *o)
{
    int i;
    int k;
    for (i = 1; i < 3; i++) {
        if (o->slot[i] && (k = func_0883D9C8(o, i != 1)) != -1) FieldMap_RequestPak(o->slot[i], k);
    }
}
