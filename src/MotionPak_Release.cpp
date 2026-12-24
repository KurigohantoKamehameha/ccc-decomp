#include "game/motion_pak.h"
#include "game/motion.h"
#include "game/motion_pak_funcs.h"
#include "game/mem_funcs.h"
#include "game/file_funcs.h"

extern "C" {
extern char Motion_Dtor[], Heap3_Delete[];
void func_08988788(void *, int, int, void *, void *, int);

void MotionPak_Release(MotionPak *motionPak)
{
    if (!motionPak)
        return;
    if (motionPak->refCount == 1) {
        if (((char *)motionPak->motions)) {
            int i;
            for (i = 0; i < motionPak->count; i++)
                ((struct Motion *)((char *)motionPak->motions))[i].data = 0;
            func_08988788(((char *)motionPak->motions), -1, 8, Motion_Dtor, Heap3_Delete, 0);
            motionPak->motions = (void *)0;
        }
        if (motionPak->file) {
            File_Free(*(void **)motionPak->file);
            Mem_Free(motionPak->file);
        }
        Mem_Free(motionPak);
    } else if (motionPak->refCount > 1)
        motionPak->refCount--;
}
}
