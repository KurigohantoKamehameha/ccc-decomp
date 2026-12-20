extern "C" int Field_Get();
extern "C" int FieldScene_Unload(int);
extern "C" int BgField_ReleaseMapPak();
extern "C" void func_089681F8(void){ int r0 = Field_Get(); if (r0 == 0) { return; } FieldScene_Unload(r0); BgField_ReleaseMapPak(); return; }
