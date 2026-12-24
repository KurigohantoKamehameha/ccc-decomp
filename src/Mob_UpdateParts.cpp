#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/render_task_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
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
