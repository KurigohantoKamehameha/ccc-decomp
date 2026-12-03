typedef struct O { char pad[0x9C]; int f9C; } O;
int func_08844738(O *);
void func_08841760(O *, int);
void func_08841D80(O *o)
{
    int r = 0;
    if (o->f9C == 1001 && func_08844738(o) == 0)
        r = 1;
    else if (o->f9C == 1002 && func_08844738(o) != 0)
        r = 1;
    if (r)
        func_08841760(o, 0);
}
