#include "game/motion.h"
#include "game/motion_funcs.h"

Motion *Motion_Ctor(Motion *s)
{
    s->data = 0;
    s->id = -1;
    return s;
}
