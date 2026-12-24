#include "game/render_task.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Part { int flags; int frame; int blend; int flip; int priority; char pad14[0x84]; float baseScaleX; char pad9C[0x18]; float baseScaleY; char padB8[0xCC]; union { int color; unsigned char c[4]; }; char pad188[0x48]; float matrixX; float matrixY; char pad1D8[8]; } Part;
typedef struct Res { char pad00[0x88]; Part *parts; char pad8C[0x44]; int layer; } Res;
void Text_Draw(float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);

Res *LayoutRes_Get(int, int);
int RenderTask_DrawNameText(Res *r, RenderTask *a) {
    const char *text = ((const char *)a->data);
    if (text && r->parts[((int)a->param)].frame != -1) {
        Part *p = &LayoutRes_Get(0x24, 1)->parts[a->param2];
        if (p->c[3]) {
            Text_Draw(p->matrixX, p->matrixY + 17.0f, p->baseScaleX, p->baseScaleY, -1, -1, text, 5, p->color, p->blend, 0x200000, r->layer, p->priority + 1, 0, 0);
        }
    }
    return 1;
}
#ifdef __cplusplus
}
#endif
