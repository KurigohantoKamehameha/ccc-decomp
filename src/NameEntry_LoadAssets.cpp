struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" char D_089B8398[1];
extern "C" char D_089B83B4[1];
extern "C" char D_089B83D4[1];
extern "C" char D_089B83F4[1];
extern "C" char D_089B8414[1];
extern "C" int NameEntryRes_Clear(void*);
extern "C" int StringList_Load(void*);
extern "C" int FileRef_Load(void*, void*, void*);
extern "C" int LayoutRes_Load(void*, int, int);
extern "C" int ResTable_Add(void*, int);
extern "C" int TexBank_Load(void*, int, int);
extern "C" void NameEntry_LoadAssets(S1* p0){ NameEntryRes_Clear(((char*)p0 + 72)); int r1 = StringList_Load((&D_089B8398)); p0->f48 = r1; int r2 = FileRef_Load((&D_089B83B4), ((char*)p0 + 76), ((char*)p0 + 80)); if (!(r2 == 0)) { int r3 = LayoutRes_Load((&D_089B83D4), 0x401, 0x1); if (!(r3 == 0)) { int r4 = ResTable_Add((&D_089B83F4), 0x401); if (!(r4 == 0)) { TexBank_Load((&D_089B8414), 0x12D, 0); } } } return; }
