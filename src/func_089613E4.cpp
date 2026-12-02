extern "C" void* BgField_Get(void);
extern "C" void Field_ReleaseMapPak(void*);
extern "C" void func_089613E4(void){ void* p = BgField_Get(); if (p) Field_ReleaseMapPak(p); }
