#include "game/pad_funcs.h"
#include "game/pad.h"

extern "C" char D_08A29A38[];
extern "C" void __record_needed_destruction(void *);

void Pad_InitGlobal(void)
{
    Pad_Init((PadRepeat *)((char *)&g_Pad));
    __record_needed_destruction(D_08A29A38);
}
