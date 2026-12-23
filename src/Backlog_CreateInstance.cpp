#include "game/funcs.h"
struct T;
extern "C" T *D_08A2B538;
extern "C" void Backlog_Ctor(T *);
extern "C" void Backlog_LoadMob(T *);
extern "C" bool Backlog_CreateInstance(void){ if (!D_08A2B538) { T *r = 0; T *p = (T *)Mem_New(0x100); if (p) { Backlog_Ctor(p); r = p; } D_08A2B538 = r; Backlog_LoadMob(r); } return D_08A2B538 != 0; }
