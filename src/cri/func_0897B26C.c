#include "game/ref.h"

struct Stream { char pad00[0xBC]; REF(void) f_BC; char padC0[0x38]; long long size; char pad100[0x18]; int handle; };
extern int func_089789F0(void *, int, long long *);

int func_0897B26C(struct Stream *stream, long long *out)
{
    long long size;
    if (stream->size > 0) {
        *out = stream->size;
        return 0;
    }
    if (stream->f_BC == 0 || stream->handle == 0) {
        *out = -1;
        return -1;
    }
    if (func_089789F0(stream->f_BC, stream->handle, &size) != 0)
        return -1;
    if (size < 0)
        return -1;
    *out = size;
    return 0;
}
