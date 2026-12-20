extern "C" int BgField_Get();
extern "C" int Field_IsServantName(int);
extern "C" int func_08961568(void){ int r0 = BgField_Get(); if (r0 == 0) { return 0; } int r1 = Field_IsServantName(r0); return r1; }
