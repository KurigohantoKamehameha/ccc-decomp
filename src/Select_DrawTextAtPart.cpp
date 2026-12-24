#include "game/mob_layout.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Part { char pad00[0x10]; int priority; char pad14[0x173]; unsigned char alpha; char pad188[0x48]; float x; float y; char pad1D8[8]; } Part;

typedef struct Obj { int flags; MobLayout *res; } Obj;
int Text_Draw(float, float, float, float, int, int, const char *, int, int, int, int, int, int, int, int);
int Mob_FindPart(MobLayout *, const char *);
void Select_DrawTextAtPart(int id, Obj *o, int x, int y, const char *name, const char *text, int rgb) {
    int i = Mob_FindPart(o->res, name);
    if (i == -1) return; {
        Part *p = &((Part *)o->res->parts)[i]; float px = p->x; float py = p->y;
        int c = (p->alpha << 24) | (((rgb >> 16) & 0xFF) << 16) | (((rgb >> 8) & 0xFF) << 8) | (rgb & 0xFF);
        Text_Draw(p->x + x, p->y + 8.0f + y + 1.0f, 1.0f, 1.0f, 0xF, -1, text, 0, c, 0, 0x200000, 0, p->priority, 0, 0);
    }
}
#ifdef __cplusplus
}
#endif
