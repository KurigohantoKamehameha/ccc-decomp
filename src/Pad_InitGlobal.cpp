#include "game/pad_funcs.h"

extern "C" char g_Pad[];
extern "C" char D_08A29A38[];
extern "C" void __record_needed_destruction(void *);

void Pad_InitGlobal(void)
{
    Pad_Init((PadRepeat *)g_Pad);
    __record_needed_destruction(D_08A29A38);
}
