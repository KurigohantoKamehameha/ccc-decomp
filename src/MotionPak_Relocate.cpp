#include "game/motion.h"
#include "game/motion_pak.h"

extern "C" {
int PackFile_GetData(void *, int);
void Motion_Relocate(Motion *);
const char *PackFile_GetName(void *, int);
int atoi(const char *);

void MotionPak_Relocate(MotionPak *motionPak)
{
    int i;
    if (motionPak == 0)
        return;
    for (i = 0; i < motionPak->count; i++) {
        int k = PackFile_GetData(motionPak->file, i);
        if (k) {
            Motion *e;
            ((Motion *)motionPak->motions)[i].data = (void *)k;
            Motion_Relocate(&((Motion *)motionPak->motions)[i]);
            e = &((Motion *)motionPak->motions)[i];
            e->id = atoi(PackFile_GetName(motionPak->file, i));
        }
    }
}
}
