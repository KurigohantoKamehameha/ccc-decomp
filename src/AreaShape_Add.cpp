extern "C" char D_08B64DF8[];
extern "C" int AreaShape_New();
extern "C" int DList_InsertAfter(void*, int);
extern "C" int AreaShape_Add(void){ int r0 = AreaShape_New(); int r1 = DList_InsertAfter((&D_08B64DF8), (r0 + 16)); return r1; }
