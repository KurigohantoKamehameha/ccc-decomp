#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" {
void *memcpy(void *, const void *, unsigned int);
void RenderTask_BuildMatrix(MobLayout *, int, RenderTask *, int);

void Mob_UpdateParts(MobLayout *mobLayout, int u, Mat4 *m, Mat4 *out)
{
    int i;
    for (i = 0; i < mobLayout->count; i++) {
        RenderTask *it = &((RenderTask *)mobLayout->parts)[i];
        if (it->flags & 1) {
            RenderTask_BuildMatrix(mobLayout, i, it, 0);
            if (i == 0) {
                if (out)
                    memcpy(out, &it->matrix, 0x40);
                if (m) {
                    Mat4 a, b;
                    memcpy(&b, m, 0x40);
                    memcpy(&a, &it->matrix, 0x40);
                    Vfpu_Mat4Mul(&a, &b, &a);
                    memcpy(&it->matrix, &a, 0x40);
                }
            }
        }
    }
}
}
