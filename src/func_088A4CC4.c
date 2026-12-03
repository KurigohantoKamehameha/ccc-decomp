struct G2 { int a; unsigned int f; };
extern struct G2 g_GameState;
extern int D_089BA248;
extern void *D_08A29A48;
extern int D_08A2CAB8;
extern void List_Init(void *, int);
extern void Layout_Init(void *);
extern void func_089A3754(void *);
extern void func_08805588(void *);
extern void func_08873C34(void *);
extern void List_PushBack(void *, void *);
extern void func_0890F160(void *, int);
extern void func_089A38A8(void *, void *, int);
typedef struct S { char p0[0x44]; void *vt; char p48[0x50 - 0x48]; char m50[0xB0 - 0x50]; char mB0[0xCC - 0xB0]; char mCC[0xE0 - 0xCC]; char mE0[4]; } S;
S *func_088A4CC4(S *s){ List_Init(s, 0); s->vt = &D_08A2CAB8; Layout_Init(s->m50); func_089A3754(s->mB0); func_08805588(s->mCC); func_08873C34(s->mE0); List_PushBack(D_08A29A48, s); func_0890F160(s, 7); func_089A38A8(s->mB0, &D_089BA248, 0); g_GameState.f |= 0x100000; return s; }
