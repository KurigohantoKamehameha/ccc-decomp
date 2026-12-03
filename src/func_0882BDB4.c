int func_08826A4C(int);
typedef struct O { char pad[0x18]; int kind; } O;
int func_0882BDB4(O *o, int *p)
{
    int r = 2;
    if (func_08826A4C(*p) == 1)
        r = 0;
    { int v = r; if (o) { if (o->kind == 0x12 || o->kind == 0x14) v = r + 1; } return v; }
}
