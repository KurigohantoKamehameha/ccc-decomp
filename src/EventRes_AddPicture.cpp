#include "game/vec.h"
#include "game/event_res_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char D_FFFFFF[];
extern unsigned int g_SurfaceHidden;

typedef struct Spr {
    Vec2A pos;
    char pad[0x10];

    union {
        int color;

        struct {
            int c;
        } k;
    } u;

    int pad1;
    int priority;
    char pad2[8];
    unsigned int flags;
    int enabled;
    char pad3[0x14];
} Spr;

typedef struct Slot {
    int id;
    char pad[0xC];
    Spr spr;
    int x;
    char pad1[0xC];
} Slot;

typedef struct O {
    char pad[0x2140];
    Slot slots[10];
    char pad2[0x2CDC - 0x2140 - 10 * 0x70];
    int count;
} O;

void EventRes_AddPicture(EventRes *eventRes, char *path, int x)
{
    if (((O *)eventRes)->count < 10) {
        int i, j = 0;
        int id;
        Spr *s;
        Vec2A v;
        for (i = 0; i < 10; i++) {
            if (((O *)eventRes)->slots[i].id < 0)
                break;
            j++;
        }
        id = ((O *)eventRes)->count + 1000;
        ((O *)eventRes)->slots[j].id = id;
        ((O *)eventRes)->slots[j].x = x;
        s = &((O *)eventRes)->slots[j].spr;
        TexBank_Load(path, id, 0);
        v.x = 0.0f;
        v.y = 0.0f;
        s->pos = v;
        s->u.k.c = (int)D_FFFFFF;
        s->u.color = -1;
        s->priority = 0;
        s->enabled = 1;
        s->flags |= g_SurfaceHidden;
        ((O *)eventRes)->count++;
    }
}
}
