#include "game/motion_data.h"
#include "game/motion.h"
#include "game/file_funcs.h"
#include "game/motion_funcs.h"

void Motion_LoadFile(Motion *r, char *src)
{
    r->data = File_Load(src, 0, 0, -1, 0, 0);
    Motion_Relocate(r);
}
