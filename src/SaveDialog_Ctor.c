struct O { void *f0; int f4; unsigned char f8, f9; char p[0x60C - 0xA]; int f60C[8]; char q[0x640 - 0x62C]; int f640; };
extern char D_08A1D050[1];
void *Heap_Get(int); void *Heap_NewOrFail(void *, int, int, int, char *, int); void *memset(void *, int, unsigned int);
struct O *SaveDialog_Ctor(struct O *o){ o->f0 = Heap_NewOrFail(Heap_Get(3), 0x67418, 2, 4, D_08A1D050, 0x9D); memset(o->f0, 0, 0x67418); o->f4 = -1; o->f8 = 0; o->f9 = 0; o->f60C[0] = 0; o->f60C[1] = 0; o->f60C[2] = 0; o->f60C[3] = 0; o->f60C[4] = 0; o->f60C[5] = 0; o->f60C[6] = 0; o->f60C[7] = 0; o->f640 = 0; return o; }
