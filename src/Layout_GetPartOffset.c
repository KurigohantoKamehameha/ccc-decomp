struct Entry88 {
    int flags;
    char pad04[0x20];
    int childOffsetY;
    char pad28[0x1B8];
};
struct Entry50 {
    int time;
    float x;
    float y;
    float scaleX;
    float scaleY;
    float rotX;
    float rotY;
    float rotZ;
    char pad20[0x10];
    int flags;
};
struct Obj3D1 {
    char pad0[0x50];
    struct Entry50 *keys;
    char pad54[0x34];
    struct Entry88 *parts;
};
struct Sub3D1 {
    int flags;
    char pad04[0x10];
    int parent;
    int f18;
    float *images;
    char pad20[0x24];
    float offsetX;
    char pad48[0x1C];
    float offsetY;
    char pad68[0x3C];
    unsigned int scaleXFlags;
    char padA8[0x18];
    unsigned int scaleYFlags;
    char padC4[0x34];
    unsigned int rotXFlags;
    char padFC[0x18];
    unsigned int rotYFlags;
    char pad118[0x18];
    unsigned int rotZFlags;
};
int Layout_GetPartOffset(struct Obj3D1 *a0, int a1, struct Sub3D1 *a2, float *a3, float *t0, float *t1) {
    float *t2 = a2->images;
    struct Entry50 *f50 = a0->keys;
    int flag = 0;
    if (a2->parent != -1) {
        a3[1] += (float)a0->parts[a2->parent].childOffsetY;
        flag = a0->parts[a2->parent].flags & 0x100;
    }
    if (f50) {
        struct Entry50 *p = &f50[a1];
        if (((p->flags & 0x10000) | flag) || (a2->flags & 0x200)) {
            if (p->rotX != 0.0f) {
                t1[0] += p->rotX;
                a2->rotXFlags |= 0x80000000;
            }
            if (p->rotY != 0.0f) {
                t1[1] += p->rotY;
                a2->rotYFlags |= 0x80000000;
            }
            if (p->rotZ != 0.0f) {
                t1[2] += p->rotZ;
                a2->rotZFlags |= 0x80000000;
            }
            a3[0] += p->x;
            a3[1] += p->y;
            if (a2->flags & 0x2000) {
                a3[0] += a2->offsetX;
                a3[1] += a2->offsetY;
            }
            t0[0] += p->scaleX;
            t0[1] += p->scaleY;
            a2->scaleXFlags |= 0x80000000;
            a2->scaleYFlags |= 0x80000000;
            p->flags &= ~0x10000;
            flag = 1;
        }
    } else {
        flag = 1;
    }
    if (*t2 != 0.0f) {
        t1[2] += *t2;
        a2->rotZFlags |= 0x80000000;
    }
    return flag;
}
