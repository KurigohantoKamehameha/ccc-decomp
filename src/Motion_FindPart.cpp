#include "game/motion.h"
#include "game/motion_funcs.h"

struct Part {
    char pad00[0x28];
    short id;
    char pad2A[0x26];
};

struct MotionData {
    int frames;
    volatile int partCount;
    float step;
    Part *parts;
};

int Motion_FindPart(Motion *motion, int id)
{
    if (id != -1) {
        MotionData *data = ((MotionData *)motion->data);
        Part *part = data->parts;
        int i = 0;
        int count = data->partCount;
        for (; i < count; i++, part++)
            if (part->id == id)
                return i;
    }
    return -1;
}
