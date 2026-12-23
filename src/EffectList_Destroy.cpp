struct Elem { char pad[0x170]; };
struct Array { Elem *list; int count; };
extern "C" void Effect_Release(Elem *);
extern "C" void EffectHeap_Free(void *);
struct Holder {
    int off;
    int i;
    Holder(int o, int k) { i = k; off = o; }
};
extern "C" void EffectList_Destroy(Array *s)
{
    int i, off;
    if (s->list) {
        i = 0;
        if (i < s->count) {
            off = 0;
            do {
                Holder h(off, i);
                Effect_Release((Elem *)((char *)s->list + off));
                i = h.i;
                off = h.off;
                i++;
                off += 0x170;
            } while (i < s->count);
        }
        if (s->list) {
            EffectHeap_Free(s->list);
            s->list = 0;
        }
    }
}
