#include "game/funcs.h"
#include "game/motion.h"
extern "C" int __vec_delete(int, int, int, int, int, int);

extern "C" void MotionKeys_Dtor(MotionKeys *motionKeys, int p1)
{
    if (!(motionKeys == 0)) {
        if (!(motionKeys->keys == 0)) {
            __vec_delete(motionKeys->keys, -1, 0x50, 0, 0x1, 0);
            motionKeys->keys = 0;
        }
        motionKeys->count = 0;
        if (!((p1 & 0x1) == 0)) {
            Mem_Free(motionKeys);
        }
    }
    return;
}
