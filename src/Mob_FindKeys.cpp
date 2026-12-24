#include "game/mob.h"
#include "game/mob_funcs.h"

struct WideKey {
    int time;
    char p4[0x30];
};

struct Key {
    int time;
    char p4[0x24];
};

struct Channel {
    int count;
    Key *keys;
};

struct Track {
    short flags;
    char p2[0xA];
    Channel *channels;
};

template <class T> static inline T *KeyAt(void *keys, unsigned int i)
{
    return (T *)keys + i;
}

void Mob_FindKeys(Mob *s, Track *track, int idx, void *prev, void *next, int time, int *prevOffset, int *nextOffset)
{
    int i;
    void *a = 0, *b = 0;
    int a0 = 0, b0 = 0;
    int wide = track->flags & 2;
    Channel *c = &track->channels[idx];
    int n = c->count;
    if (wide) {
        WideKey *keys = (WideKey *)c->keys;
        for (i = 0; i < n; i++) {
            WideKey *timed = KeyAt<WideKey>(keys, i);
            WideKey *k = &keys[i];
            if (i >= s->extraFromKey) {
                if ((timed->time + s->extraFrames) << 8 >= time) {
                    b = k;
                    b0 = s->extraFrames;
                    break;
                }
                a0 = s->extraFrames;
            } else {
                if (KeyAt<Key>(c->keys, i)->time << 8 >= time) {
                    b = k;
                    break;
                }
            }
            a = k;
        }
    } else {
        for (i = 0; i < n; i++) {
            int t = c->keys[i].time;
            Key *k = &c->keys[i];
            if (i >= s->extraFromKey) {
                if ((t + s->extraFrames) << 8 >= time) {
                    b = k;
                    b0 = s->extraFrames;
                    break;
                }
                a0 = s->extraFrames;
            } else {
                if (t << 8 >= time) {
                    b = k;
                    break;
                }
            }
            a = k;
        }
    }
    *((void **)prev) = a;
    *((void **)next) = b;
    *prevOffset = a0;
    *nextOffset = b0;
}
