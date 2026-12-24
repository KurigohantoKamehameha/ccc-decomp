#include "game/funcs.h"
#include "game/motion.h"
extern "C" int __vec_delete(int, int, int, int, int, int);

extern "C" void MotionKeys_Dtor(MotionKeys *p0, int p1)
{
    if (!(p0 == 0)) {
        if (!(p0->keys == 0)) {
            __vec_delete(p0->keys, -1, 0x50, 0, 0x1, 0);
            p0->keys = 0;
        }
        p0->count = 0;
        if (!((p1 & 0x1) == 0)) {
            Mem_Free(p0);
        }
    }
    return;
}
