#include "game/render_task.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Part { int f00; int f04; int f08; int f0C; int f10; char pad14[0x84]; float f98; char pad9C[0x18]; float fB4; char padB8[0xCC]; union { int f184; unsigned char c[4]; }; char pad188[0x48]; float f1D0; float f1D4; char pad1D8[8]; } Part;
typedef struct Res { char pad00[0x88]; Part *parts; char pad8C[0x44]; int fD0; } Res;
void Text_Draw(float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);

Res *LayoutRes_Get(int, int);
int RenderTask_DrawNameText(Res *r, RenderTask *a) {
    const char *text = ((const char *)a->text);
    if (text && r->parts[((int)a->font)].f04 != -1) {
        Part *p = &LayoutRes_Get(0x24, 1)->parts[a->f28];
        if (p->c[3]) {
            Text_Draw(p->f1D0, p->f1D4 + 17.0f, p->f98, p->fB4, -1, -1, text, 5, p->f184, p->f08, 0x200000, r->fD0, p->f10 + 1, 0, 0);
        }
    }
    return 1;
}
#ifdef __cplusplus
}
#endif
