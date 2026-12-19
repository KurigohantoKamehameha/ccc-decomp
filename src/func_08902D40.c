struct Vec4 {
    float x, y, z;
    int w;
};
struct Slot {
    int f0;
    int f4;
    int f8;
    int fC;
    struct Vec4 v1;
    struct Vec4 v2;
    struct Vec4 v3;
    struct Vec4 v4;
};
struct Entry {
    char pad[0x10];
    struct Slot s0;
    struct Slot s1;
    struct Slot s2;
};
struct Obj {
    int f0;
};
struct Entry *func_08902ADC(struct Obj *, int);
void func_08902D40(struct Obj *s, int a1, int idx, int a3, int a4, struct Vec4 *v1, struct Vec4 *v2, struct Vec4 *v3) {
    struct Slot *slot = 0;
    struct Entry *e;
    if (idx < 0 || idx >= 3) return;
    e = func_08902ADC(s, a1);
    if (!e) return;
    switch (idx) {
    case 0: slot = &e->s0; break;
    case 1: slot = &e->s1; break;
    case 2: slot = &e->s2; break;
    }
    slot->f0 = a3;
    slot->f4 = 0;
    slot->f8 = a4;
    slot->v1 = *v1;
    slot->v2 = *v2;
    slot->v3 = *v3;
    slot->v4 = slot->v1;
    s->f0 |= 0x200;
}
