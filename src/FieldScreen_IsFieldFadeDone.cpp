#include "game/field_scene.h"
#include "game/field_funcs.h"
#include "game/field_screen_funcs.h"

extern "C" {
typedef struct X {
    char pad[0x190];
    int fadeFlags;
    int fadeTime;
    int fadeDuration;
} X;

typedef struct Y {
    char pad[0x88];
    X *tasks;
} Y;

typedef struct Sub {
    char pad[0xD4];
    Y *owner;
} Sub;

typedef struct P {
    char pad[0x50];
    Sub sub;
} P;

int FieldScreen_IsFieldFadeDone(int arg0, int arg1, int arg2, int arg3)
{
    FieldScene *f = (FieldScene *)Field_Get();
    P *p;
    Sub *s;
    if (f == 0)
        return 1;
    p = (P *)f->screenTask;
    if (p == 0)
        return 1;
    s = &p->sub;
    if (s) {
        X *x = s->owner->tasks;
        if (x->fadeFlags & 1)
            return x->fadeTime == x->fadeDuration << 8;
    }
    return 1;
}
}
