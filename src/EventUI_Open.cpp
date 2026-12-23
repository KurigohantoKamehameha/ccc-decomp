extern "C" int D_08B64F90;
extern "C" int EventUI_StartOpen(int, int, int, int);
extern "C" void EventUI_Open(int p0, int p1){ if (D_08B64F90 == 0) { return; } EventUI_StartOpen(D_08B64F90, p0, p1, p1); return; }
