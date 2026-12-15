typedef struct P { int a; int b; } P;
typedef struct O { char pad[8]; P *pairs; void **items; void **objs; char pad1[0x1E - 0x14]; unsigned char npairs; unsigned char nitems; unsigned char nobjs; } O;
void func_08947A50(void *);
void func_08956D24(void *);
void func_08947D80(void *);
void func_0895315C(O *);
void func_08953D5C(O *);
void func_089531F8(O *o)
{
    int i;
    for (i = 0; i < o->npairs; i++) func_08947A50(&o->pairs[i]);
    o->pairs = 0;
    for (i = o->nitems - 1; i >= 0; i--) {
        func_08956D24(o->items[i]);
        o->items[i] = 0;
    }
    func_08947A50(o->items);
    o->items = 0;
    for (i = o->nobjs - 1; i >= 0; i--) {
        func_08947D80(o->objs[i]);
        o->objs[i] = 0;
    }
    func_08947A50(o->objs);
    o->objs = 0;
    func_0895315C(o);
    func_08953D5C(o);
}
