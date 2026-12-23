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
extern void Model_Relocate(void *);
extern void MotionPak_Relocate(void *);
extern void CamBank_Relocate(void *);
extern void UvAnimData_Relocate(void *);
void func_088427BC(Owner *s)
{
    if (s->unit) {
        Model_Relocate(&s->unit->state);
        if (s->unit->holder->record->resource)
            MotionPak_Relocate(s->unit->holder->record->resource);
    }
    if (s->resource)
        CamBank_Relocate(s->resource);
    if (s->record) {
        Model_Relocate(*(void **)s->record->f0);
        if (s->mode == 0x28)
            UvAnimData_Relocate((char *)s->record->f0 + 0x24);
        Record *r = s->record;
        if (*(unsigned int *)((char *)r + 4))
            MotionPak_Relocate(r->resource);
    }
}
