extern "C" void func_08910808(void *);
struct Elem { char pad[0x40]; };
struct Owner { int f0; Elem e[2]; };
struct Holder {
    Elem *p;
    int i;
    Holder(Elem *a, int b) { i = b; p = a; }
};
extern "C" void func_08912FB4(Owner *o)
{
    int i = 0;
    Elem *p = o->e;
    do {
        Holder h(p, i);
        func_08910808(h.p);
        i = h.i;
        p = h.p;
        i++;
        p++;
    } while (i < 2);
}
