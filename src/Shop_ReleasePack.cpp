#include "game/shop_funcs.h"

extern "C" char s_pack_shop_pak[];
extern "C" int Pak_ReleaseByName(void *);
extern "C" int Pak_Release(void *);

void Shop_ReleasePack(void)
{
    Pak_ReleaseByName((&s_pack_shop_pak));
    Pak_Release((&s_pack_shop_pak));
}
