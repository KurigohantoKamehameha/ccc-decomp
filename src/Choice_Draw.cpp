#include "game/choice.h"
#include "game/mob_layout.h"
#include "game/choice_funcs.h"
#include "game/mob_funcs.h"

union Color {
    int v;

    struct {
        unsigned char r, g, b, a;
    };
};

struct Part {
    char p[0x10];
    int priority;
    char q[0x170];
    Color c;
    char r[0x48];
    float x, y;
    char s[8];
};

struct Lay {
    int f0;
    MobLayout *mob;
};

extern "C" {
extern const char *D_08A2956C[6];
void Text_DrawFormatted(
    float, float, float, float, int, int, int, int, int, int, char *, int, unsigned int, int, int, int, int, int, int);
}

void Choice_Draw(Choice *s, int i)
{
    if (i >= 0 && (unsigned int)i < 6) {
        int n = Mob_FindPart((Script *)(((Lay *)s->mob)->mob), D_08A2956C[i]);
        if (n >= 0) {
            Part *p = &((Part *)((Lay *)s->mob)->mob->parts)[n];
            float x = p->x, y = p->y;
            int c = p->c.v;
            if (((unsigned char *)s + i)[0x280])
                c = (p->c.a << 24) | ((p->c.g >> 1) << 16) | ((p->c.g >> 1) << 8) | (p->c.r >> 1);
            if (s->row == i)
                c = (p->c.a << 24) | 0x48300D;
            Text_DrawFormatted(
                x, y + 8.0f, 1.0f, 1.0f, 15, -1, 4, 2, -1, 99, s->text[i], 0, c, 0, 0x200000, 0, p->priority, 0, 0);
        }
    }
}
