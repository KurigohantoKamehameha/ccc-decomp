#include "game/vec.h"
#include "game/mob_layout.h"
struct DayResult;

extern "C" {
typedef struct It {
    char p[0x10];
    int priority;
    char q[0x38 - 0x14];
    float x;
    char r[0x58 - 0x3C];
    float y;
    char s[0x187 - 0x5C];
    unsigned char a;
    char t[0x1E0 - 0x188];
} It;

typedef struct O {
    int a;
    MobLayout *mdl;
} O;

int Mob_FindPart(MobLayout *, const char *);
void Number_Draw(Vec4 *, int, int, int, unsigned int, int, int);

void DayResult_DrawTextAtPart(DayResult *dayResult, void *oArg, int x, int y, const char *name, int s, int c)
{
    void *u = (void *)dayResult;
    O *o = (O *)oArg;
    int i = Mob_FindPart(o->mdl, name);
    It *it;
    Vec4 p;
    if (i == -1)
        return;
    it = &((It *)o->mdl->parts)[i];
    p.x = it->x + x + 8.0f;
    p.y = it->y + y - 2.0f;
    Number_Draw(&p, s, 1, 1, (it->a << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF), 0,
        it->priority);
}
}
