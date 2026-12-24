#include "game/uv_anim_pak.h"

extern "C" UvAnimPak *UvAnimPak_AddRef(UvAnimPak *uvAnimPak)
{
    if (uvAnimPak)
        uvAnimPak->refCount++;
    return uvAnimPak;
}
