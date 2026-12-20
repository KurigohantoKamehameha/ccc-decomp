struct T { char b[0xD0]; };
extern "C" struct T *D_08A28C70;
extern "C" void *Mem_New(unsigned);
extern "C" void DungeonNext_Ctor(struct T *);
extern "C" bool func_08893940(void){ if (!D_08A28C70) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xD0); if (p) { DungeonNext_Ctor(p); r = p; } D_08A28C70 = r; } return D_08A28C70 != 0; }
