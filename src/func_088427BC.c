typedef struct { void *f0,*resource; } Record;
typedef struct { char pad[8]; Record *record; } Holder;
typedef struct { char pad[0x3F0]; int state; char gap[0x4E8]; Holder *holder; } Unit;
typedef struct {
    Unit *unit;
    char pad04[0xC];
    Record *record;
    int f14, mode;
    char pad1C[0x12D0];
    void *resource;
} Owner;
extern void func_08900EC0(void *);
extern void func_088F81C4(void *);
extern void func_088F28C0(void *);
extern void func_0890B068(void *);
void func_088427BC(Owner *s)
{
    if (s->unit) {
        func_08900EC0(&s->unit->state);
        if (s->unit->holder->record->resource)
            func_088F81C4(s->unit->holder->record->resource);
    }
    if (s->resource)
        func_088F28C0(s->resource);
    if (s->record) {
        func_08900EC0(*(void **)s->record->f0);
        if (s->mode == 0x28)
            func_0890B068((char *)s->record->f0 + 0x24);
        Record *r = s->record;
        if (*(unsigned int *)((char *)r + 4))
            func_088F81C4(r->resource);
    }
}
