#include "../compat/label.h"

#include "address.h"
#include "hardware.h"

// The start of the graphics library's own state, up to the list it is writing.
typedef struct GuContext {
    uint32_t start, stall, current;
} GuContext;

typedef struct GuState {
    uint8_t before[0x48];
    uint32_t context;
} GuState;

extern GuState D_08AF2C84;

// The PSP's chip skips commands with the number 0, whatever else they hold.
static void Write(uint32_t label)
{
    GuContext *context = Address_Get(D_08AF2C84.context);
    *(uint32_t *)Address_Get(context->current) = label;
    context->current += 4;
}

void Label_Shapes(const void *thing, int isNew)
{
    Write(!thing ? 0 : isNew ? LABEL_NEW : Address_Of(thing) >> 4 & 0xFFFFFF);
}

void Label_CutShapes(void)
{
    Write(LABEL_CUT);
}

void Label_Place(LabelPlace place)
{
    static uint32_t things;
    static LabelPlace last;
    int marginX, marginY;
    Hardware_GetMargins(&marginX, &marginY);
    // Movies are redrawn in every shape of the picture.
    if (!marginX && !marginY && place != LABEL_MOVIE)
        place = LABEL_MIDDLE;
    if (place == LABEL_MIDDLE && last == LABEL_MIDDLE)
        return;
    last = place;
    Write((uint32_t)GE_PLACE << 24 | (++things & 0xFFFF) << 8 | place);
}
