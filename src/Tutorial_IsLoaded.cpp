extern "C" int g_Tutorial;
extern "C" int Tutorial_IsReady(int);
extern "C" int Tutorial_IsLoaded(void){ if (!(g_Tutorial == 0)) { int r0 = Tutorial_IsReady(g_Tutorial); return (r0 & 0xFF); } return 0x1; }
