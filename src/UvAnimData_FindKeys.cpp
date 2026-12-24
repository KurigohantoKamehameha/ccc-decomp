#include "game/uv_anim_data.h"
#include "game/uv_anim_data_funcs.h"

extern "C" {
typedef struct Key {
    int t;
    int pad[3];
} Key;

typedef struct Track {
    char pad[0x40];
    int id;
    int n;
    Key *keys;
} Track;

typedef struct Anim {
    int pad;
    float rate;
    int n;
    Track *tracks;
} Anim;

void UvAnimData_FindKeys(UvAnimData *uvAnimData, int id, void *prev, void *next, float t)
{
    Anim *a = (Anim *)uvAnimData->data;
    Track *tr = 0;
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
        return;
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
            return;
        }
    }
    return;
}
}
