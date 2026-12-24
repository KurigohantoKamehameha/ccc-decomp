#include "game/text_field_funcs.h"
#include "game/text_funcs.h"

extern "C" {
unsigned int TextField_CalcHeight(int src, unsigned int wrap)
{
    unsigned int local_10;

    if (src == 0) {
        return 0;
    }
    local_10 = 0;
    Text_Parse((char *)src, 0xf, 0xf, wrap, 0xffffffff, 0, (int *)&local_10, 0, 0, 0, 10);
    return local_10;
}
}
