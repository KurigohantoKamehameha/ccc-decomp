extern "C" int D_08B6CD40;
extern "C" int *ScreenFilter_Get(void);
extern "C" void FieldScreen_SetFilterOn(unsigned char a){ int *p = ScreenFilter_Get(); *p = a ? D_08B6CD40 : 0; }
