struct Elem { char pad[0x170]; };
struct Array { Elem *list; int count; };
extern "C" void func_08954628(Elem *);
extern "C" void func_08947A50(void *);
struct Holder {
    int off;
    int i;
    Holder(int o, int k) { i = k; off = o; }
};
extern "C" void func_0895576C(Array *s)
{
    int i, off;
    if (s->list) {
        i = 0;
        if (i < s->count) {
            off = 0;
            do {
                Holder h(off, i);
                func_08954628((Elem *)((char *)s->list + off));
                i = h.i;
                off = h.off;
                i++;
                off += 0x170;
            } while (i < s->count);
        }
        if (s->list) {
            func_08947A50(s->list);
            s->list = 0;
        }
    }
}
