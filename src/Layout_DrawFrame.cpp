#include "game/mob_part.h"
struct MobLayout;

extern "C" {
struct Obj3CE {
    char pad0[0x60];
    void (**partCallbacks)(struct Obj3CE *, struct MobPart *, int, int);
    char pad64[0x20];
    int partCount;
    struct MobPart *parts;
};

void Layout_DrawPart(struct Obj3CE *, struct MobPart *, int, int, float, float);

int Layout_DrawFrame(MobLayout *mobLayout, MobPart *mobPart, int a2, int a3, float f0, float f1)
{
    Obj3CE *a0 = (Obj3CE *)mobLayout;
    int i, count;
    void (**cbs)(struct Obj3CE *, struct MobPart *, int, int);
    int *p;
    if (!mobPart->images) {
        return 1;
    }
    p = mobPart->images;
    {
        int off = p[1] * 3 + 2;
        p += off;
    }
    cbs = a0->partCallbacks;
    if (*p == 0) {
        return 1;
    }
    count = 0;
    for (i = 0; i < a0->partCount; i++) {
        int *q;
        for (q = p + 1; *q != -1; q++) {
            struct MobPart *e = &a0->parts[*q];
            if (e->drawOrder != i)
                continue;
            if (!(e->flags & 4)) {
                if (a3) {
                    Layout_DrawPart(a0, e, a2, *q, f0, f1);
                } else {
                    Layout_DrawPart(a0, e, e->color.word, *q, f0, f1);
                }
                if (cbs) {
                    if (cbs[*q]) {
                        cbs[*q](a0, e, a2, a3);
                    }
                }
            }
            count++;
            if (a0->partCount == count) {
                i = 0x100;
                break;
            }
        }
    }
    return 2;
}
}
