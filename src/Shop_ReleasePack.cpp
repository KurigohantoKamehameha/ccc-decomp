extern "C" char s_pack_shop_pak[];
extern "C" int Pak_ReleaseByName(void*);
extern "C" int Pak_Release(void*);
extern "C" int Shop_ReleasePack(void){ Pak_ReleaseByName((&s_pack_shop_pak)); int r1 = Pak_Release((&s_pack_shop_pak)); return r1; }
