#include "game/motion_pak.h"
#include "game/motion.h"

extern "C" {
extern char Motion_Dtor[], Heap3_Delete[];
void func_08988788(void *, int, int, void *, void *, int);
void File_Free(void *);
void Mem_Free(void *);

void MotionPak_Release(struct MotionPak *t)
{
    if (!t)
        return;
    if (t->refCount == 1) {
        if (((char *)t->motions)) {
            int i;
            for (i = 0; i < t->count; i++)
                ((struct Motion *)((char *)t->motions))[i].data = 0;
            func_08988788(((char *)t->motions), -1, 8, Motion_Dtor, Heap3_Delete, 0);
            t->motions = (void *)0;
        }
        if (t->file) {
            File_Free(*(void **)t->file);
            Mem_Free(t->file);
        }
        Mem_Free(t);
    } else if (t->refCount > 1)
        t->refCount--;
}
}
