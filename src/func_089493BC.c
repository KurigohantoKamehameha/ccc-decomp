struct U { char p[0x30]; float x, y, z; };
struct U *func_0894D8B0(int); void *sceGuGetMemory(int); void func_08998788(void *, float, float, float); void sceGuDrawArray(int, int, int, void *, void *);
void func_089493BC(int a, int k, unsigned short id){ struct U *u = func_0894D8B0((short)id); switch (k) { case 0: { void *v = sceGuGetMemory(0xC); func_08998788(v, u->x, u->y, u->z); sceGuDrawArray(0, 0x180, 1, 0, v); } break; case 1: { void *v = sceGuGetMemory(0xC); func_08998788(v, u->x, u->y, u->z); sceGuDrawArray(0, 0x180, 1, 0, v); } break; } }
