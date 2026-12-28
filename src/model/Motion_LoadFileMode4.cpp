#include "game/motion_data.h"
#include "game/motion.h"
#include "game/file_funcs.h"
#include "game/motion_funcs.h"

void Motion_LoadFileMode4(Motion *motion, char *src)
{
    motion->data = File_Load(src, FILE_AT_HEAP_END, 0, -1, 0, 0);
    Motion_Relocate(motion);
}
