#include "../compat/label.h"

#include "address.h"

// The start of the graphics library's own state, up to the list it is writing.
typedef struct GuContext {
    uint32_t *start, *stall, *current;
} GuContext;

typedef struct GuState {
    uint8_t before[0x48];
    GuContext *context;
} GuState;

extern GuState D_08AF2C84;

// The PSP's chip skips commands with the number 0, whatever else they hold.
static void Write(uint32_t label)
{
    *D_08AF2C84.context->current++ = label;
}

void Label_Shapes(const void *thing, int isNew)
{
    Write(!thing ? 0 : isNew ? LABEL_NEW : Address_Of(thing) >> 4 & 0xFFFFFF);
}

void Label_CutShapes(void)
{
    Write(LABEL_CUT);
}
