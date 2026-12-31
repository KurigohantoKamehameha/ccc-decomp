#include "game/addr.h"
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
            int v = (Addr)header->parts;
            int r = 0;
            if (v)
                r = v + (Addr)&header->parts;
            header->parts = (MotionPart *)r;
        }
        header = (MotionData *)motion->data;
        item = header->parts;
        for (i = 0; i < header->partCount; i++, header = (MotionData *)motion->data) {
            {
                int r = 0;
                int v = item[i].positions;
                if (v)
                    r = v + (Addr)&item[i].positions;
                item[i].positions = r;
            }
            {
                int r = 0;
                int v = item[i].rotations;
                if (v)
                    r = v + (Addr)&item[i].rotations;
                item[i].rotations = r;
            }
            {
                int r = 0;
                int v = item[i].scales;
                if (v)
                    r = v + (Addr)&item[i].scales;
                item[i].scales = r;
            }
            if (((MotionData *)motion->data)->flags & MOTION_DATA_FOUR_TRACKS) {
                {
                    int r = 0;
                    int v = item[i].d;
                    if (v)
                        r = v + (Addr)&item[i].d;
                    item[i].d = r;
                }
            }
        }
        header->flags |= MOTION_DATA_RELOCATED;
    }
}
}
