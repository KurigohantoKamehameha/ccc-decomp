typedef struct T { int a; int b; } T;
typedef struct O { char pad[0x28C]; char f28C[0x14]; int f2A0; } O;
int NameEntry_FindKanjiRow(O *, int, T *);
int CharTable_GetRowLength(void *, int);
int NameEntry_GetScrollRows(O *o)
{
    T t;
    int r = 0;
    t.a = 0;
    t.b = 0;
    if (NameEntry_FindKanjiRow(o, o->f2A0, &t) == 1) {
        int v = CharTable_GetRowLength(o->f28C, t.a);
        if (v >= 100)
            r = v / 20 + (v % 20 > 0) - 5;
    }
    return r;
}
