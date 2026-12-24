#include "game/script.h"
#include "game/script_task.h"
extern "C" char g_ScriptTaskList[];
extern "C" int g_TaskList;

extern "C" int ListLink_InsertAfter(void*, void*);
extern "C" int ScriptTask_NewId();
extern "C" int List_PushBack(int, ScriptTask*);
extern "C" int ScriptTask_LoadFile(ScriptTask* p0, const char *path){ int r0 = Script_LoadFile((Script *)((char*)p0 + 80), path); if (!(r0 != 0)) { return -1; } ListLink_InsertAfter((&g_ScriptTaskList), ((char*)p0 + 304)); p0->linkTask = p0; int r2 = ScriptTask_NewId(); p0->id = r2; List_PushBack(g_TaskList, p0); return p0->id; }
