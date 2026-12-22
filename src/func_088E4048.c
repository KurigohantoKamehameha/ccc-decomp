struct Pool { int count; unsigned int elem_size; char list[12]; };
void *Mem_NewArray(int);
void DList_Init(void *);
void DList_InsertAfter(void *, void *);
struct Pool *func_088E4048(int elem_size, int count) {
    char *e = 0; struct Pool *p; int i;
    p = (struct Pool *)Mem_NewArray((elem_size + 0xC) * count + 0x14);
    DList_Init(p->list);
    p->count = count;
    e = (char *)p;
    p->elem_size = elem_size;
    e = (char *)p + 0x14;
    for (i = 0; i < count; i++) {
        char *d = e + 0xC; *(void **)e = d;
        DList_InsertAfter(p->list, e);
        e = (char *)(elem_size + (int)e + 0xC);
    }
    return p;
}
