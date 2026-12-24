#include "game/motion.h"

struct Model;

struct Listener {
    virtual void OnMotion(Model *, Motion *, int, int);
};

struct Model {
    int flags;
    char p4[0x7C];
    Motion *cur;
    Motion *prev;
    int count;
    Motion *motions[32];
    float time;
    float f110;
    float rangeStart, rangeEnd;
    float f11C;
    float blend;
    float speed;
    float t0, t1;
    char p130[0x15];
    unsigned char loop;
    char p146[0xAA];
    Listener *listener;
};

extern "C" float Motion_GetLength(Motion *);

extern "C" void Model_PlayMotion(Model *o, int kind, int key, unsigned char loop, unsigned char fade, float time)
{
    Motion *m = 0;
    o->loop = loop;
    int idx = -1;
    if (kind == 0) {
        if (key < 0 || key >= 32)
            return;
        m = o->motions[key];
        idx = key;
    } else if (kind == 1) {
        for (int i = 0; i < o->count; i++) {
            Motion *a = o->motions[i];
            if (a && a->id == key) {
                m = a;
                idx = i;
                break;
            }
        }
    }
    if (m) {
        if (fade == 1 && o->cur && o->prev != o->cur && o->cur != m) {
            o->prev = o->cur;
            if (o->flags & 1) {
                o->t0 = o->time;
                if (o->t0 > Motion_GetLength(o->prev))
                    o->t0 = Motion_GetLength(o->prev);
                o->t1 = 1.0f / o->speed;
                if (o->t1 > Motion_GetLength(m))
                    o->t1 = Motion_GetLength(m);
            } else {
                o->t0 = o->time;
                o->t1 = 0.0f;
            }
            o->blend = 0.0f;
            o->time = 0.0f;
        } else {
            o->blend = 1.0f;
        }
        o->cur = m;
        o->time = time < 0.0f ? 0.0f : time;
    }
    o->rangeStart = -1.0f;
    o->rangeEnd = -1.0f;
    if (o->listener)
        o->listener->OnMotion(o, o->cur, kind, idx);
}
