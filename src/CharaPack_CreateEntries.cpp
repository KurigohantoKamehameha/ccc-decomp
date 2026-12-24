#include "game/chara_pack_funcs.h"
#include "game/chara_pack_entry.h"

extern "C" char CharaPackEntry_Ctor[];
extern "C" int __vec_new(int, int, int, void *);

int CharaPack_CreateEntries(void)
{
    int result = __vec_new(0, 0x32, 0xC0, (&CharaPackEntry_Ctor));
    g_CharaPackEntries = (CharaPackEntry *)result;
    return result;
}
