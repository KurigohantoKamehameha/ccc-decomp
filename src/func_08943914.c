typedef struct Obj { char p0[0xD8]; short id; } Obj;
Obj *Elem_NewOrFail(void);
int func_08943198(Obj *, int, int, short, unsigned char, int);
void func_0894385C(Obj *);
int func_08943914(int a, int b, short c, unsigned char d, int e)
{
    Obj *o = Elem_NewOrFail();
    if (o) {
        if (func_08943198(o, a, b, c, d, e)) return o->id;
        func_0894385C(o);
    }
    return -1;
}
