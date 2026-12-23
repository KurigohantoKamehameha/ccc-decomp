struct S { char pad[0x4]; int v; };
extern "C" int CharTable_GetRowCount(S* s){ return s->v; }
