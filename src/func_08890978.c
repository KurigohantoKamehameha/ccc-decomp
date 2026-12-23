typedef struct T { int a; int b; } T;
typedef struct O { char pad[0x28C]; char f28C[0x14]; int f2A0; } O;
int func_0888FBAC(O *, int, T *);
int CharTable_GetRowLength(void *, int);
int func_08890978(O *o)
{
    T t;
    int r = 0;
    t.a = 0;
    t.b = 0;
    if (func_0888FBAC(o, o->f2A0, &t) == 1) {
        int v = CharTable_GetRowLength(o->f28C, t.a);
        if (v >= 100)
            r = v / 20 + (v % 20 > 0) - 5;
    }
    return r;
}
