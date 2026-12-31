#include "game/ref.h"
#include "game/motion.h"
#include "game/motion_data.h"
#include "game/motion_funcs.h"

float Motion_GetLength(Motion *motion)
{
    if (!((MotionData *)motion->data))
        return 0.0f;
    return ((MotionData *)motion->data)->length;
}

struct FindPartMotionData {
    int frames;
    volatile int partCount;
    float step;
    REF(MotionPart) parts;
};

int Motion_FindPart(Motion *motion, int id)
{
    if (id != -1) {
        FindPartMotionData *data = (FindPartMotionData *)motion->data;
        MotionPart *part = data->parts;
        int i = 0;
        int count = data->partCount;
        for (; i < count; i++, part++)
            if (part->id == id)
                return i;
    }
    return -1;
}
