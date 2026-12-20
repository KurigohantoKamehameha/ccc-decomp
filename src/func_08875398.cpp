struct T { char b[2832]; };
extern "C" struct T *D_08B64F80;
extern "C" void *Mem_New(unsigned);
extern "C" void EquipMenu_Ctor(struct T *, int, int);
extern "C" bool func_08875398(int a, int b){ if (!D_08B64F80) { struct T *r = 0; struct T *p = (struct T *)Mem_New(2832); if (p) { EquipMenu_Ctor(p, a, b); r = p; } D_08B64F80 = r; } return D_08B64F80 != 0; }
