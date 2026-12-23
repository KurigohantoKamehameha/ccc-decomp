struct Anim { char pad00[4]; int f04; char pad08[0x78]; int f80; char pad84[0x10C - 0x84]; float frame; float speed; float lo, hi; float scale; float blend, step; char pad128[4]; float next; char pad130[0x15]; unsigned char loop; };
extern "C" {
float Motion_GetLength(int);
void Model_AdvanceMotion(Anim *);
}
void Model_AdvanceMotion(Anim *a) {
    if (!a->f04) return;
    float d = a->speed * a->scale;
    if (a->f80) {
        if (a->blend != 1.0f) {
            a->blend += a->step;
            if (!(a->blend < 1.0f)) {
                a->blend = 1.0f;
                a->frame = a->next;
            }
        }
        a->frame += d;
    } else {
        a->frame += d;
    }
    if (!a->f80) return;
    {
        float end = Motion_GetLength(a->f80);
        float h, lo, cur, hi, l;
        h = a->hi; cur = a->frame; hi = end; lo = 0.0f; l = a->lo;
        if (!(h < 0.0f)) hi = h;
        if (!(l < 0.0f)) lo = l;
        if (a->loop) {
            if (cur > hi) { a->frame = lo; cur = lo; }
            if (cur < lo) a->frame = hi;
        } else {
            if (cur > hi) a->frame = hi;
        }
    }
}
