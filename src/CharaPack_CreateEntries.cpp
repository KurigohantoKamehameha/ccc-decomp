extern "C" char CharaPackEntry_Ctor[];
extern "C" int g_CharaPackEntries;
extern "C" int __vec_new(int, int, int, void*);
extern "C" int CharaPack_CreateEntries(void){ int r0 = __vec_new(0, 0x32, 0xC0, (&CharaPackEntry_Ctor)); g_CharaPackEntries = r0; return r0; }
