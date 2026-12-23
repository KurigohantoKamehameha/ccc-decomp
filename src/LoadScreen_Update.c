typedef struct { int f0; void *ptr; } Entry;
typedef struct { char pad[0x48]; Entry *entry; unsigned int flags; int ticks; } State;
extern int Pak_PendingCount(void);
extern void Mob_Update(Entry *);
extern void Mob_UpdateParts(void *, void *, void *, void *);
void LoadScreen_Update(State *s)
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
    Mob_Update(s->entry);
    Mob_UpdateParts(s->entry->ptr, 0, 0, 0);
}
