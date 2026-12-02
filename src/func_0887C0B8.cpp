struct T;
extern "C" struct T *D_08B64FA4;
extern "C" void *Mem_New(unsigned);
extern "C" void InfoMatrix_Init(struct T *, int, int);
extern "C" bool func_0887C0B8(int a, int b){  if (!D_08B64FA4) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x6260); if (p) { InfoMatrix_Init(p, a, b); r = p; } D_08B64FA4 = r;  } return D_08B64FA4 != 0; }
