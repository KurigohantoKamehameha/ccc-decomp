struct Key { unsigned short frame; char jump; char pad; int tag; };
struct Anim { float time; char flags; unsigned char idx; };
extern int D_08AEFEDC;
struct Key *func_089441FC(void *, unsigned char, int);
struct Key *func_08944534(struct Anim *a, void *p1, unsigned char p2, float dt) {
    struct Key *ret = 0;
    if ((a->flags & 1) && !(a->flags & 0x10) && a->time < 16384.0f) {
        struct Key *k = func_089441FC(p1, p2, a->idx + 1);
        float t;
        if (!(a->time < (float)k->frame)) {
            if (k->jump >= 0 && k->tag == 0 && k->tag == D_08AEFEDC) {
                struct Key *k2 = func_089441FC(p1, p2, k->jump);
                a->time = (float)k2->frame;
                t = a->time + dt;
                a->idx = k->jump;
            } else {
                t = a->time + dt;
                a->idx++;
            }
            a->flags |= 2;
        } else {
            t = a->time + dt;
            a->flags &= ~2;
            if (k->frame == 0x4000) {
                a->flags |= 0x10;
            }
        }
        a->time = t;
        ret = func_089441FC(p1, p2, a->idx);
    }
    return ret;
}
