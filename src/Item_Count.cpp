struct S1;
struct S1 { int f0; };
extern "C" S1* g_ItemTable;
extern "C" int Item_Count(void){ return g_ItemTable->f0; }
