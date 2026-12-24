#include "game/mob_layout.h"
#include "game/render_task.h"

union Color {
    int rgba;

    struct {
        unsigned char r, g, b, a;
    };
};

struct ColorTrack {
    Color cur, from, to;
    int flags, time, dur;
};

extern "C" {
void RenderTask_Clear(RenderTask *);
float sinf(float);
void TextTask_Update(MobLayout *, RenderTask *);
void RenderTask_BuildMatrix(MobLayout *, int, RenderTask *, void *);
void MobTask_Update(MobLayout *, RenderTask *);
void RenderTask_UpdateAll(MobLayout *);
}
#define LERPC(k, A, B) c->cur.k = c->A.k + (c->B.k - c->A.k) / (float)total * c->time;
#define LERP4(A, B) LERPC(r, A, B) LERPC(g, A, B) LERPC(b, A, B) LERPC(a, A, B)
#define LINEAR(t, bit)                                                                                                 \
    {                                                                                                                  \
        t->time += o->speed;                                                                                           \
        int total = t->duration << 8;                                                                                  \
        if (t->time >= total) {                                                                                        \
            t->current = t->to;                                                                                        \
            t->flags &= ~(bit);                                                                                        \
        } else                                                                                                         \
            t->current = t->from + (t->to - t->from) / (float)total * (float)t->time;                                  \
        e->flags |= 2;                                                                                                 \
    }
#define EASEIN(t, bit)                                                                                                 \
    {                                                                                                                  \
        t->time += o->speed;                                                                                           \
        int time = t->time, total = t->duration << 8;                                                                  \
        if (time >= total) {                                                                                           \
            t->current = t->to;                                                                                        \
            t->flags &= ~(bit);                                                                                        \
        } else {                                                                                                       \
            time *= time;                                                                                              \
            total *= total;                                                                                            \
            while (time > 0x40000) {                                                                                   \
                time /= 2;                                                                                             \
                total /= 2;                                                                                            \
            }                                                                                                          \
            t->current = t->from + (t->to - t->from) * (float)time / (float)total;                                     \
        }                                                                                                              \
        e->flags |= 2;                                                                                                 \
    }
#define EASEOUT(t, bit)                                                                                                \
    {                                                                                                                  \
        t->time += o->speed;                                                                                           \
        int time = t->time, total = t->duration << 8;                                                                  \
        if (time >= total) {                                                                                           \
            t->current = t->to;                                                                                        \
            t->flags &= ~(bit);                                                                                        \
        } else {                                                                                                       \
            time = total - time;                                                                                       \
            time *= time;                                                                                              \
            total *= total;                                                                                            \
            while (time > 0x40000) {                                                                                   \
                time /= 2;                                                                                             \
                total /= 2;                                                                                            \
            }                                                                                                          \
            t->current = t->to + (t->from - t->to) * (float)time / (float)total;                                       \
        }                                                                                                              \
        e->flags |= 2;                                                                                                 \
    }

static inline float Wrap(float a)
{
    return a > 180.0f ? a - 360.0f : a < -180.0f ? a + 360.0f : a;
}

static inline float Fix(int step)
{
    return (float)step / 256.0f;
}

void RenderTask_UpdateAll(MobLayout *o)
{
    for (int i = 0; i < o->count; i++) {
        RenderTask *e = &((RenderTask *)o->parts)[i];
        if (!(e->flags & 1))
            continue;
        int j, k, bits;
        ColorTrack *c = ((ColorTrack *)&e->color);
        bits = c->flags;
        for (j = 0; j < 4; j++) {
            if (bits & 1)
                switch (j) {
                case 0:
                case 3: {
                    c->time += o->speed;
                    int total = c->dur << 8;
                    if (c->time < total) {
                        LERP4(from, to)
                    } else if (j == 3) {
                        RenderTask_Clear(e);
                        continue;
                    } else {
                        c->cur.rgba = c->to.rgba;
                        c->flags &= ~1;
                    }
                    break;
                }
                case 1: {
                    c->time += o->speed;
                    int total = c->dur << 8;
                    if (c->time < total) {
                        LERP4(from, to)
                    } else {
                        c->time = 0;
                        c->cur.rgba = c->to.rgba;
                        c->flags &= ~2;
                        c->flags |= 4;
                    }
                    break;
                }
                case 2: {
                    c->time += o->speed;
                    int total = c->dur << 8;
                    if (c->time < total) {
                        LERP4(to, from)
                    } else {
                        c->time = 0;
                        c->cur.rgba = c->from.rgba;
                        c->flags &= ~4;
                        c->flags |= 2;
                    }
                    break;
                }
                }
            bits >>= 1;
        }
        for (k = 0; k < 3; k++) {
            TaskPosTrack *t = &e->position[k];
            bits = t->flags;
            for (j = 0; j < 6; j++) {
                if (bits & 1)
                    switch (j) {
                    case 0:
                        LINEAR(t, 1) break;
                    case 1:
                        EASEIN(t, 2) break;
                    case 2:
                        EASEOUT(t, 4) break;
                    case 3:
                        t->current += t->offset * Fix(o->speed);
                        if (t->current <= t->from)
                            t->current += t->to - t->from;
                        if (t->current > t->to)
                            t->current += t->from - t->to;
                        e->flags |= 2;
                        break;
                    case 5:
                        t->current += t->offset * Fix(o->speed);
                        e->flags |= 2;
                        break;
                    }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskTrack *t = &e->scale[k];
            bits = t->flags;
            for (j = 0; j < 3; j++) {
                if (bits & 1)
                    switch (j) {
                    case 0:
                        LINEAR(t, 1) break;
                    case 1:
                        EASEIN(t, 2) break;
                    case 2:
                        EASEOUT(t, 4) break;
                    }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskTrack *t = &e->rotation[k];
            bits = t->flags;
            for (j = 0; j < 4; j++) {
                if (bits & 1)
                    switch (j) {
                    case 0:
                        t->current += t->from * Fix(o->speed);
                        t->current = Wrap(t->current);
                        e->flags |= 2;
                        break;
                    case 1:
                        LINEAR(t, 2) break;
                    case 2:
                        EASEIN(t, 4) break;
                    case 3:
                        EASEOUT(t, 8) break;
                    }
                bits >>= 1;
            }
        }
        for (k = 0; k < 3; k++) {
            TaskWave *w = &e->wave[k];
            bits = w->flags;
            for (j = 0; j < 3; j++) {
                if (bits & 1)
                    switch (j) {
                    case 0:
                    case 1:
                    case 2: {
                        float dt = (float)o->speed / 256.0f;
                        w->current = w->amplitude * sinf(w->angle * 0.017453292f);
                        w->angle += w->speed * dt;
                        w->amplitude -= dt * (w->amplitude - w->amplitude * w->damping);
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
        if (e->parent != -1)
            e->flags |= 2;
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
