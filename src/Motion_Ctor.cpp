#include "game/motion.h"

extern "C" Motion *Motion_Ctor(Motion *s)
{
    s->data = 0;
    s->id = -1;
    return s;
}
