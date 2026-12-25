#include "game/motion.h"
#include "game/motion_data.h"
#include "game/motion_funcs.h"

float Motion_GetLength(Motion *motion)
{
    if (!((MotionData *)motion->data))
        return 0.0f;
    return ((MotionData *)motion->data)->length;
}

struct Part {
    char pad00[0x28];
    short id;
    char pad2A[0x26];
};

struct FindPartMotionData {
    int frames;
    volatile int partCount;
    float step;
    Part *parts;
};

int Motion_FindPart(Motion *motion, int id)
{
    if (id != -1) {
        FindPartMotionData *data = ((FindPartMotionData *)motion->data);
        Part *part = data->parts;
        int i = 0;
        int count = data->partCount;
        for (; i < count; i++, part++)
            if (part->id == id)
                return i;
    }
    return -1;
}
