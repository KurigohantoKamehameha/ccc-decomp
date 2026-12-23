struct Mob { char p[0x1C]; int *prio; };
struct S { struct Mob *mob; };
extern "C" {
struct Mob *Mob_CreateOrFail(int, void *, int, int, int);
bool func_088B9A70(struct S *s, void *layout, int prio) {
    if (!layout) return 0;
    struct Mob *m = Mob_CreateOrFail(1, layout, -1, 0, 0);
    if (!m) return 0;
    s->mob = m;
    *m->prio = prio;
    return 1;
}
}

