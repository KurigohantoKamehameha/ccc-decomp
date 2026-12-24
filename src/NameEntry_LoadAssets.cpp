struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" char s_interface_nameentry_msg_bin[1];
extern "C" char s_interface_nameentry_kanji_bin[1];
extern "C" char s_interface_nameentry_ne_all_dat[1];
extern "C" char s_interface_nameentry_0000_mob[1];
extern "C" char s_interface_nameentry_0000_txb[1];
extern "C" int NameEntryRes_Clear(void*);
extern "C" int StringList_Load(void*);
extern "C" int FileRef_Load(void*, void*, void*);
extern "C" int LayoutRes_Load(void*, int, int);
extern "C" int ResTable_Add(void*, int);
extern "C" int TexBank_Load(void*, int, int);
extern "C" void NameEntry_LoadAssets(S1* p0){ NameEntryRes_Clear(((char*)p0 + 72)); int r1 = StringList_Load((&s_interface_nameentry_msg_bin)); p0->f48 = r1; int r2 = FileRef_Load((&s_interface_nameentry_kanji_bin), ((char*)p0 + 76), ((char*)p0 + 80)); if (!(r2 == 0)) { int r3 = LayoutRes_Load((&s_interface_nameentry_ne_all_dat), 0x401, 0x1); if (!(r3 == 0)) { int r4 = ResTable_Add((&s_interface_nameentry_0000_mob), 0x401); if (!(r4 == 0)) { TexBank_Load((&s_interface_nameentry_0000_txb), 0x12D, 0); } } } return; }
