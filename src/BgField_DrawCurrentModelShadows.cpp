extern "C" void* BgField_Get(void);
extern "C" void BgField_DrawModelShadows(void*);
extern "C" void BgField_DrawCurrentModelShadows(void){ void* p = BgField_Get(); if (p) BgField_DrawModelShadows(p); }
