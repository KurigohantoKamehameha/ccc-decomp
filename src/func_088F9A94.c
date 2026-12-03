typedef struct O { unsigned int flags; char p4[0xC]; char m10[0x2E0 - 0x10]; void *a; void *b; } O;
extern void func_088E3550(void *);
extern void func_088E1B68(void *);
extern void func_088F2AD0(void *, int);
extern void Mem_Free(void *);
void func_088F9A94(O *o)
{
    if (o->b) {
        if (o->flags & 2) func_088E3550(o->b);
        else func_088E1B68(o->b);
    }
    if (o->a) func_088E1B68(o->a);
    if (o) {
        func_088F2AD0(o->m10, 2);
        Mem_Free(o);
    }
}
