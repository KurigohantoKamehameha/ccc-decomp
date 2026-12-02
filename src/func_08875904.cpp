struct PMF { short d; short i; void *f; };
struct S { char pad[0x8EC]; char m[0x10]; int st; };
extern "C" char D_089B502C[1];
extern "C" struct PMF D_089B4F48;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void Task_SetPhase(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void Task_SetState(void *, const struct PMF *, bool);
extern "C" void func_08875904(struct S *s){ switch (s->st) { case 0: Pak_Request(D_089B502C, 0, -1, 0, 0); Task_SetPhase(s->m, 1); break; case 1: if (!func_0890DA38()) Task_SetState(s->m, &D_089B4F48, false); break; } }
