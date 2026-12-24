#include "game/funcs.h"
#include "game/motion.h"

extern "C" void Motion_Release(Motion *r)
{
    if (r->data) {
        File_Free((int)(r->data));
        r->data = 0;
    }
}
