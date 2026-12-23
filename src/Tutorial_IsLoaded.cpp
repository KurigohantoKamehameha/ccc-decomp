extern "C" int D_08A29210;
extern "C" int Tutorial_IsReady(int);
extern "C" int Tutorial_IsLoaded(void){ if (!(D_08A29210 == 0)) { int r0 = Tutorial_IsReady(D_08A29210); return (r0 & 0xFF); } return 0x1; }
