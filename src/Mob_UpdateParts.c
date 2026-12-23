#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/mob_layout.h"
typedef struct It { unsigned int flags; char p[0x1A0 - 4]; Mat4 mat; } It;

void *memcpy(void *, const void *, unsigned int);
void RenderTask_BuildMatrix(MobLayout *, int, It *, int);
void Mob_UpdateParts(MobLayout *l, int u, Mat4 *m, Mat4 *out)
{
    int i;
    for (i = 0; i < l->count; i++) {
        It *it = &((It *)l->parts)[i];
        if (it->flags & 1) {
            RenderTask_BuildMatrix(l, i, it, 0);
            if (i == 0) {
                if (out) memcpy(out, &it->mat, 0x40);
                if (m) {
                    Mat4 a, b;
                    memcpy(&b, m, 0x40);
                    memcpy(&a, &it->mat, 0x40);
                    Vfpu_Mat4Mul(&a, &b, &a);
                    memcpy(&it->mat, &a, 0x40);
                }
            }
        }
    }
}
