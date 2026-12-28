#include "game/motion.h"
#include "game/motion_data.h"
#include "game/motion_funcs.h"
extern "C" {
void Motion_Relocate(Motion *motion)
{
    int i;
    MotionPart *item;
    MotionData *header = (MotionData *)motion->data;
    if (!(header->flags & MOTION_DATA_RELOCATED)) {
        {
            int v = (int)header->parts;
            int r = 0;
            if (v)
                r = v + (int)&header->parts;
            header->parts = (MotionPart *)r;
        }
        header = (MotionData *)motion->data;
        item = header->parts;
        for (i = 0; i < header->partCount; i++, header = (MotionData *)motion->data) {
            {
                int r = 0;
                int v = item[i].a;
                if (v)
                    r = v + (int)&item[i].a;
                item[i].a = r;
            }
            {
                int r = 0;
                int v = item[i].b;
                if (v)
                    r = v + (int)&item[i].b;
                item[i].b = r;
            }
            {
                int r = 0;
                int v = item[i].c;
                if (v)
                    r = v + (int)&item[i].c;
                item[i].c = r;
            }
            if (((MotionData *)motion->data)->flags & MOTION_DATA_FOUR_TRACKS) {
                {
                    int r = 0;
                    int v = item[i].d;
                    if (v)
                        r = v + (int)&item[i].d;
                    item[i].d = r;
                }
            }
        }
        header->flags |= MOTION_DATA_RELOCATED;
    }
}
}
