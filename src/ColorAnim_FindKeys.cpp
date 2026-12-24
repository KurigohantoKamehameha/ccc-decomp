#include "game/color_anim.h"
#include "game/color_anim_funcs.h"

extern "C" {
typedef struct Key {
    int t;
    int pad[4];
} Key;

typedef struct ColorAnimTrack {
    char pad[0x20];
    int id;
    int n;
    int pad2;
    Key *keys;
} ColorAnimTrack;

typedef struct Anim {
    int pad;
    float rate;
    int n;
    ColorAnimTrack *tracks;
} Anim;

void *ColorAnim_FindKeys(ColorAnim *colorAnim, int id, void *prev, void *next, float t)
{
    Anim *a = (Anim *)colorAnim->data;
    ColorAnimTrack *tr = 0;
    float rate = a->rate;
    Key *k;
    int i;
    for (i = 0; i < a->n; i++) {
        if (a->tracks[i].id == id) {
            tr = &a->tracks[i];
            break;
        }
    }
    if (tr == 0)
        return 0;
    k = tr->keys;
    for (i = 0; i < tr->n; i++, k++) {
        if (!(rate * k->t < t)) {
            if (i != 0) {
                *((Key **)prev) = k - 1;
                *((Key **)next) = k;
            } else {
                *((Key **)next) = k;
                *((Key **)prev) = k;
            }
            return tr;
        }
    }
    return tr;
}
}
