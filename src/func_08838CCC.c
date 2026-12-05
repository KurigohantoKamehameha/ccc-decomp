typedef struct {
    char pad[0xF4]; void *units[4]; char gap104[0x228]; unsigned int flags;
    char gap330[0xB0]; void *hud;
} Battle;
extern int func_088423E0(void *), func_0884F118(Battle *, void *);
extern void func_08857ABC(void *, void *, void *);
extern int func_088384D8(Battle *), func_08838304(Battle *), func_0883B864(Battle *);
extern void func_088384FC(Battle *), func_08838358(Battle *);
int func_08838CCC(Battle *b)
{
    int result = 0;
    void **units = b->units;
    if (func_088423E0(units[1]) && !func_0884F118(b, 0)) {
        func_08857ABC(b->hud, 0, 0);
        b->flags &= ~0x40u;
        if (func_088384D8(b)) {
            b->flags |= 0x20;
            func_088384FC(b);
        } else if (func_08838304(b)) {
            b->flags |= 0x10;
            func_08838358(b);
        } else {
            result = func_0883B864(b);
        }
    }
    return result;
}
