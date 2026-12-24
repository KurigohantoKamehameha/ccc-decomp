#include "game/shop_funcs.h"

extern "C" char s_pack_shop_pak[];
extern "C" int Pak_ReleaseByName(void *);
extern "C" int Pak_Release(void *);

int Shop_ReleasePack(void)
{
    Pak_ReleaseByName((&s_pack_shop_pak));
    int result = Pak_Release((&s_pack_shop_pak));
    return result;
}
