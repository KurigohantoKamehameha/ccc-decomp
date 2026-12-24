#include "game/motion.h"
#include "game/motion_pak.h"

extern "C" {
int PackFile_GetData(void *, int);
void Motion_Relocate(Motion *);
const char *PackFile_GetName(void *, int);
int atoi(const char *);

void MotionPak_Relocate(MotionPak *s)
{
    int i;
    if (s == 0)
        return;
    for (i = 0; i < s->count; i++) {
        int k = PackFile_GetData(s->file, i);
        if (k) {
            Motion *e;
            ((Motion *)s->motions)[i].data = (void *)k;
            Motion_Relocate(&((Motion *)s->motions)[i]);
            e = &((Motion *)s->motions)[i];
            e->id = atoi(PackFile_GetName(s->file, i));
        }
    }
}
}
