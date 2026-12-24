#include "game/vec.h"

struct Part { int flags, frame, blend, flip, priority; char pad14[0x170]; union { int color; unsigned char c[4]; }; char pad188[0x48]; float x, y; char pad1D8[8]; };
struct LayoutRes { char pad00[0x88]; Part *parts; };
struct Slot { char pad00[0x1C]; const char *name; int f20, part, iconPart; };
struct Sprite { Vec2W pos; int f10[4]; int color; int prio; };
extern "C" {
extern int D_08AEFE10;
extern Sprite D_08AEFE20;
extern int D_08A2A388;
extern int D_08A2A37C[1];
extern int g_NamePlateLayer;
LayoutRes *LayoutRes_Get(int, int);
void *SkillIcon_Get(void);
void SkillIcon_RequestFromNamePlate(void *);
int NamePlate_FindIconId(const char *);
void Surface_CtorWithImage(Sprite *, Vec2W *, int, int, int, int);
void __record_needed_destruction(void *);
void Surface_SetResource(Sprite *, int);
void Surface_Draw(Sprite *);
int RenderTask_DrawNameIcon(LayoutRes *, Slot *);
}
static inline void SetPrio(Sprite *s, int p) { s->prio = p; }
int RenderTask_DrawNameIcon(LayoutRes *res, Slot *s) {
    const char *name = s->name;
    int r = 1;
    if (!name || res->parts[s->part].frame == -1) return r;
    {
        Part *p = &LayoutRes_Get(0x20, 1)->parts[s->iconPart];
        if (!p->c[3]) return r;
        {
            void *q = SkillIcon_Get();
            if (q) SkillIcon_RequestFromNamePlate(q);
            int id = NamePlate_FindIconId(name);
            if (id != -1) D_08A2A388 = id;
            Vec2W pos;
            float x = p->x, y = p->y; pos.x = x; pos.y = y;
            if (!D_08AEFE10) {
                D_08AEFE10 = r;
                Surface_CtorWithImage(&D_08AEFE20, &pos, D_08A2A388, p->color, p->priority + 1, true);
                __record_needed_destruction(D_08A2A37C);
            }
            D_08AEFE20.pos = pos;
            Surface_SetResource(&D_08AEFE20, D_08A2A388);
            D_08AEFE20.color = p->color;
            if (g_NamePlateLayer < 0) SetPrio(&D_08AEFE20, 0); else SetPrio(&D_08AEFE20, g_NamePlateLayer);
            Surface_Draw(&D_08AEFE20);
        }
    }
    return r;
}
