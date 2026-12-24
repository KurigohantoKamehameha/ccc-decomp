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

extern "C" void Model_PlayMotion(Model *model, int kind, int key, unsigned char loop, unsigned char fade, float time)
{
    Motion *m = 0;
    model->loop = loop;
    int idx = -1;
    if (kind == 0) {
        if (key < 0 || key >= 32)
            return;
        m = model->motions[key];
        idx = key;
    } else if (kind == 1) {
        for (int i = 0; i < model->count; i++) {
            Motion *a = model->motions[i];
            if (a && a->id == key) {
                m = a;
                idx = i;
                break;
            }
        }
    }
    if (m) {
        if (fade == 1 && model->cur && model->prev != model->cur && model->cur != m) {
            model->prev = model->cur;
            if (model->flags & 1) {
                model->t0 = model->time;
                if (model->t0 > Motion_GetLength(model->prev))
                    model->t0 = Motion_GetLength(model->prev);
                model->t1 = 1.0f / model->speed;
                if (model->t1 > Motion_GetLength(m))
                    model->t1 = Motion_GetLength(m);
            } else {
                model->t0 = model->time;
                model->t1 = 0.0f;
            }
            model->blend = 0.0f;
            model->time = 0.0f;
        } else {
            model->blend = 1.0f;
        }
        model->cur = m;
        model->time = time < 0.0f ? 0.0f : time;
    }
    model->rangeStart = -1.0f;
    model->rangeEnd = -1.0f;
    if (model->listener)
        model->listener->OnMotion(model, model->cur, kind, idx);
}
