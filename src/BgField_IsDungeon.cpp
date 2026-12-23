struct S { void* v; };
extern "C" void Area_IsDungeon(void*);
extern "C" void BgField_IsDungeon(S* s){ Area_IsDungeon(s->v); }
