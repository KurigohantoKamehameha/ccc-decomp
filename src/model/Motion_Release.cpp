#include "game/motion.h"
#include "game/file_funcs.h"
#include "game/motion_funcs.h"

void Motion_Release(Motion *r)
{
    if (r->data) {
        File_Free(r->data);
        r->data = 0;
    }
}
