#include "game/script.h"

struct S1;
struct S1 { char pad0[0x48]; int f48; char pad4C[0xEC]; S1* f138; };
extern "C" char D_08B6C748[];
extern "C" int D_08A29A48;

extern "C" int ListLink_InsertAfter(void*, void*);
extern "C" int ScriptTask_NewId();
extern "C" int List_PushBack(int, S1*);
extern "C" int ScriptTask_LoadFile(S1* p0, const char *path){ int r0 = Script_LoadFile((Script *)((char*)p0 + 80), path); if (!(r0 != 0)) { return -1; } ListLink_InsertAfter((&D_08B6C748), ((char*)p0 + 304)); p0->f138 = p0; int r2 = ScriptTask_NewId(); p0->f48 = r2; List_PushBack(D_08A29A48, p0); return p0->f48; }
