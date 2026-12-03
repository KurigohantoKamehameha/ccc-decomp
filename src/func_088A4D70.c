struct G2 { int a; unsigned int f; };
extern struct G2 g_GameState;
extern int D_08A2CAB8;
extern void func_08873DCC(void *, int);
extern void func_0880559C(void *, int);
extern void func_089A3794(void *, int);
extern void Layout_Delete(void *, int);
extern void List_Release(void *, int);
extern void Mem_Free(void *);
typedef struct S { char p0[0x44]; void *vt; char p48[0x50 - 0x48]; char m50[0xB0 - 0x50]; char mB0[0xCC - 0xB0]; char mCC[0xE0 - 0xCC]; char mE0[4]; } S;
void func_088A4D70(S *s, unsigned int flags){ if (s) { s->vt = &D_08A2CAB8; g_GameState.f &= ~0x100000; func_08873DCC(s->mE0, 2); func_0880559C(s->mCC, 2); func_089A3794(s->mB0, 2); Layout_Delete(s->m50, 2); List_Release(s, 0); if (flags & 1) Mem_Free(s); } }
