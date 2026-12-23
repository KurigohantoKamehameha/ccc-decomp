union Color { int rgba; struct { unsigned char r, g, b, a; }; };
struct ColorTrack { Color cur, from, to; int flags, time, dur; };
struct PosTrack { float cur, f4, from, to, speed; int flags, time, dur; };
struct Track { float cur, f4, from, to; int flags, time, dur; };
struct Wave { float cur, angle, speed, amp, damp; int flags; };
struct Item { int flags; char p4[0x10]; int link; char p18[8]; int type; char p24[0x10]; PosTrack pos[3]; Track scale[3]; Track rot[3]; Wave wave[3]; ColorTrack color; char p19C[0x44]; };
struct Layer { int f0; int step; char p8[0x7C]; int num; Item *items; };
extern "C" {
void RenderTask_Clear(Item *);
float func_08988F74(float);
void TextTask_Update(Layer *, Item *);
void RenderTask_BuildMatrix(Layer *, int, Item *, void *);
void MobTask_Update(Layer *, Item *);
void RenderTask_UpdateAll(Layer *);
}
#define LERPC(k, A, B) c->cur.k = c->A.k + (c->B.k - c->A.k) / (float)total * c->time;
#define LERP4(A, B) LERPC(r, A, B) LERPC(g, A, B) LERPC(b, A, B) LERPC(a, A, B)
#define LINEAR(t, bit) { \
    t->time += o->step; \
    int total = t->dur << 8; \
    if (t->time >= total) { t->cur = t->to; t->flags &= ~(bit); } \
    else t->cur = t->from + (t->to - t->from) / (float)total * (float)t->time; \
    e->flags |= 2; }
#define EASEIN(t, bit) { \
    t->time += o->step; \
    int time = t->time, total = t->dur << 8; \
    if (time >= total) { t->cur = t->to; t->flags &= ~(bit); } \
    else { \
        time *= time; total *= total; \
        while (time > 0x40000) { time /= 2; total /= 2; } \
        t->cur = t->from + (t->to - t->from) * (float)time / (float)total; } \
    e->flags |= 2; }
#define EASEOUT(t, bit) { \
    t->time += o->step; \
    int time = t->time, total = t->dur << 8; \
    if (time >= total) { t->cur = t->to; t->flags &= ~(bit); } \
    else { \
        time = total - time; time *= time; total *= total; \
        while (time > 0x40000) { time /= 2; total /= 2; } \
        t->cur = t->to + (t->from - t->to) * (float)time / (float)total; } \
    e->flags |= 2; }
static inline float Wrap(float a) { return a > 180.0f ? a - 360.0f : a < -180.0f ? a + 360.0f : a; }
static inline float Fix(int step) { return (float)step / 256.0f; }
void RenderTask_UpdateAll(Layer *o) {
    for (int i = 0; i < o->num; i++) {
        Item *e = &o->items[i];
        if (!(e->flags & 1)) continue;
        int j, k, bits;
        ColorTrack *c = &e->color;
        bits = c->flags;
        for (j = 0; j < 4; j++) {
            if (bits & 1) switch (j) {
            case 0:
            case 3: {
                c->time += o->step;
                int total = c->dur << 8;
                if (c->time < total) { LERP4(from, to) }
                else if (j == 3) { RenderTask_Clear(e); continue; }
                else { c->cur.rgba = c->to.rgba; c->flags &= ~1; }
                break;
            }
            case 1: {
                c->time += o->step;
                int total = c->dur << 8;
                if (c->time < total) { LERP4(from, to) }
                else { c->time = 0; c->cur.rgba = c->to.rgba; c->flags &= ~2; c->flags |= 4; }
                break;
            }
            case 2: {
                c->time += o->step;
                int total = c->dur << 8;
                if (c->time < total) { LERP4(to, from) }
                else { c->time = 0; c->cur.rgba = c->from.rgba; c->flags &= ~4; c->flags |= 2; }
                break;
            }
            }
            bits >>= 1;
        }
        for (k = 0; k < 3; k++) {
            PosTrack *t = &e->pos[k];
            bits = t->flags;
            for (j = 0; j < 6; j++) {
                if (bits & 1) switch (j) {
                case 0: LINEAR(t, 1) break;
                case 1: EASEIN(t, 2) break;
                case 2: EASEOUT(t, 4) break;
                case 3:
                    t->cur += t->speed * Fix(o->step);
                    if (t->cur <= t->from) t->cur += t->to - t->from;
                    if (t->cur > t->to) t->cur += t->from - t->to;
                    e->flags |= 2;
                    break;
                case 5:
                    t->cur += t->speed * Fix(o->step);
                    e->flags |= 2;
                    break;
                }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            Track *t = &e->scale[k];
            bits = t->flags;
            for (j = 0; j < 3; j++) {
                if (bits & 1) switch (j) {
                case 0: LINEAR(t, 1) break;
                case 1: EASEIN(t, 2) break;
                case 2: EASEOUT(t, 4) break;
                }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            Track *t = &e->rot[k];
            bits = t->flags;
            for (j = 0; j < 4; j++) {
                if (bits & 1) switch (j) {
                case 0:
                    t->cur += t->from * Fix(o->step);
                    t->cur = Wrap(t->cur);
                    e->flags |= 2;
                    break;
                case 1: LINEAR(t, 2) break;
                case 2: EASEIN(t, 4) break;
                case 3: EASEOUT(t, 8) break;
                }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            Wave *w = &e->wave[k];
            bits = w->flags;
            for (j = 0; j < 3; j++) {
                if (bits & 1) switch (j) {
                case 0:
                case 1:
                case 2: {
                    float dt = (float)o->step / 256.0f;
                    w->cur = w->amp * func_08988F74(w->angle * 0.017453292f);
                    w->angle += w->speed * dt;
                    w->amp -= dt * (w->amp - w->amp * w->damp);
                    e->flags |= 2;
                    break;
                }
                }
                bits >>= 1;
            }
        }
        switch (e->type & 0xFFFF) {
        case 9:
        case 0x1B:
            TextTask_Update(o, e);
            break;
        case 8:
            e->flags |= 2;
            break;
        }
        if (e->link != -1) e->flags |= 2;
        if (e->flags & 2) {
            RenderTask_BuildMatrix(o, i, e, 0);
            e->flags &= ~2;
        }
        switch (e->type & 0xFFFF) {
        case 10:
        case 18:
        case 21:
        case 29:
            MobTask_Update(o, e);
            break;
        }
    }
}
