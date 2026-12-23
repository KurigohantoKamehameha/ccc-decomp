extern "C" int Pak_PendingCount();
extern "C" int func_08957470();
extern "C" int func_089574F0(int);
extern "C" void LoadWait_Update(void){ int r0 = Pak_PendingCount(); if (r0 != 0) { return; } int r1 = func_08957470(); func_089574F0(r1); return; }
