#include "game/motion.h"
#include "game/file_funcs.h"
#include "game/motion_funcs.h"

void Motion_Release(Motion *motion)
{
    if (motion->data) {
        File_Free(motion->data);
        motion->data = 0;
    }
}
