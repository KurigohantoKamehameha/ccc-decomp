extern "C" int PropTable_Get();
extern "C" int func_088DE4D0(int, int);
extern "C" void PropTable_SetModelLoop(int p0, int p1){ int r0 = PropTable_Get(); if (r0 == 0) { return; } func_088DE4D0(r0, p1); return; }
