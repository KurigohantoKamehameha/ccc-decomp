typedef struct { int f0; void *ptr; } Entry;
typedef struct { char pad[0x48]; Entry *entry; unsigned int flags; int ticks; } State;
extern int Pak_PendingCount(void);
extern void func_088E6D64(Entry *);
extern void func_088E48E4(void *, void *, void *, void *);
void func_0889412C(State *s)
{
    if (!(s->flags & 2)) {
        int ticks;
        if (!Pak_PendingCount())
            return;
        ticks = ++s->ticks;
        s->ticks = ticks <= 150 ? ticks : 150;
        if (!(s->flags & 1) && s->ticks < 150)
            return;
    }
    func_088E6D64(s->entry);
    func_088E48E4(s->entry->ptr, 0, 0, 0);
}
