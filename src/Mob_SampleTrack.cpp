#include "game/mob.h"

struct K {
    union {
        int i[13];

        struct {
            int time;
            float x, y, scaleX, scaleY, rotX, rotY, rotZ;
            int drawOrder, imageIndex, color, color2, flags;
        };
    };
};

struct H {
    short flags;
    int trackCount;
};

extern "C" {
int Mob_GetTrackLength(Mob *, H *, int);
void Mob_FindKeys(Mob *, H *, int, K **, K **, int, int *, int *);
void Mob_LerpKey(Mob *, K *, K *, K *, float, float);
void Mob_LerpWideKey(Mob *, K *, K *, K *, float, float);
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline void Sc(float *v, float m)
{
    v[0] *= m;
    v[1] *= m;
}

inline void Sc2(K &v, float m)
{
    v.x *= m;
    v.y *= m;
}

extern "C" K *Mob_SampleTrack(Mob *s, K *mobKey, H *mobAnim, int k, int t)
{
    K *a;
    K *b;
    int i0 = 0;
    int i1 = 0;
    K kk;
    if (!(k < mobAnim->trackCount))
        return 0;
    if (((int *)s->trackEnabled) && ((int *)s->trackEnabled)[k] == 0)
        return 0;
    int len = Mob_GetTrackLength(s, mobAnim, k) << 8;
    t = len < t ? len : t;
    Mob_FindKeys(s, mobAnim, k, &a, &b, t, &i0, &i1);
    if (!a)
        a = b;
    if (a && b) {
        int t1 = b->time + i1;
        int t0 = a->time + i0;
        float dur = t1 - t0;
        if (dur == 0.0f)
            dur = 1.0f;
        dur *= 256.0f;
        float rem = t - (t0 << 8);
        if (mobAnim->flags & 2)
            Mob_LerpKey(s, &kk, a, b, dur, rem);
        else
            Mob_LerpWideKey(s, &kk, a, b, dur, rem);
        kk.rotX = a->rotX + (b->rotX - a->rotX) / dur * rem;
        kk.rotY = (b->time + i1) << 8 == t ? b->rotY : a->rotY;
        if ((b->time + i1) << 8 == t) {
            kk.drawOrder = b->drawOrder;
            kk.imageIndex = b->imageIndex;
        } else {
            kk.drawOrder = a->drawOrder;
            kk.imageIndex = a->imageIndex;
        }
        if ((s->flags & 8) && (k == 0 || k == 1 || k == 2)) {
            kk.x *= s->scale;
            kk.y *= s->scale;
        }
        if (kk.x == mobKey->x && kk.y == mobKey->y && kk.scaleX == mobKey->scaleX && kk.scaleY == mobKey->scaleY && kk.rotX == mobKey->rotX &&
            kk.rotY == mobKey->rotY && kk.rotZ == mobKey->rotZ) {
            mobKey->flags = kk.flags | (mobKey->flags & 0x10000);
            mobKey->color = kk.color;
            mobKey->color2 = kk.color2;
            mobKey->drawOrder = kk.drawOrder;
            mobKey->imageIndex = kk.imageIndex;
        } else {
            *mobKey = kk;
            mobKey->flags |= 0x10000;
        }
    } else {
        mobKey->flags |= 0x10000;
    }
    return a;
}
