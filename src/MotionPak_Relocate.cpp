#include "game/motion.h"
#include "game/motion_pak.h"
#include "game/libc_funcs.h"
#include "game/motion_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/pack_file_funcs.h"

extern "C" {
void MotionPak_Relocate(MotionPak *motionPak)
{
    int i;
    if (motionPak == 0)
        return;
    for (i = 0; i < motionPak->count; i++) {
        int k = (int)PackFile_GetData((ObjFilePack *)motionPak->file, i);
        if (k) {
            Motion *e;
            ((Motion *)motionPak->motions)[i].data = (void *)k;
            Motion_Relocate(&((Motion *)motionPak->motions)[i]);
            e = &((Motion *)motionPak->motions)[i];
            e->id = atoi(PackFile_GetName((ObjFilePack *)motionPak->file, i));
        }
    }
}
}
