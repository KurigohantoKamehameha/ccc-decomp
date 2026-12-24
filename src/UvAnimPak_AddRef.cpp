#include "game/uv_anim_pak.h"

extern "C" UvAnimPak *UvAnimPak_AddRef(UvAnimPak *o)
{
    if (o)
        o->refCount++;
    return o;
}
