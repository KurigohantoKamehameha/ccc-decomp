#include "game/motion.h"

extern "C" struct Motion *Motion_Ctor(struct Motion *s)
{
    s->data = 0;
    s->id = -1;
    return s;
}
