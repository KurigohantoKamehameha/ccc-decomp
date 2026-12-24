#include "game/uv_anim_pak.h"
#include "game/uv_anim_pak_funcs.h"

UvAnimPak *UvAnimPak_AddRef(UvAnimPak *uvAnimPak)
{
    if (uvAnimPak)
        uvAnimPak->refCount++;
    return uvAnimPak;
}
