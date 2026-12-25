#include "game/anim_arc_header_funcs.h"
#include "game/mem_funcs.h"

int *AnimArcHeader_Ctor(int *header)
{
    header[0] = 0;
    header[1] = 0;
    header[2] = 4;
    header[3] = 0;
    header[4] = 0x20;
    header[5] = 0;
    header[6] = 0;
    header[7] = 0;
    return header;
}

void AnimArcHeader_Dtor(void *header, int flag)
{
    if (header && (flag & 1))
        Mem_Free(header);
}
