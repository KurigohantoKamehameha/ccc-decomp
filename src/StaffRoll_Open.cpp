struct T { char b[0x150]; };
extern "C" struct T *g_StaffRoll;
extern "C" void *Mem_New(unsigned);
extern "C" void StaffRoll_Ctor(struct T *);
extern "C" bool StaffRoll_Open(void){ if (!g_StaffRoll) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x150); if (p) { StaffRoll_Ctor(p); r = p; } g_StaffRoll = r; } return g_StaffRoll != 0; }
