#include "game/motion_data.h"
#include "game/motion.h"

extern "C" MotionData *File_Load(void *, int, int, int, int, int);
extern "C" void Motion_Relocate(Motion *);

extern "C" void Motion_LoadFileMode4(Motion *r, void *src)
{
    r->data = File_Load(src, 4, 0, -1, 0, 0);
    Motion_Relocate(r);
}
