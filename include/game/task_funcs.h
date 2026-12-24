#ifndef GAME_TASK_FUNCS_H
#define GAME_TASK_FUNCS_H

typedef struct MethodPtr MethodPtr;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;
typedef struct Task Task;

#ifdef __cplusplus
extern "C" {
#endif
void Task_AddChild(Task *task, Task *child);
Task *Task_Ctor(Task *task, int owner);
void Task_DeleteChildren(Task *task);
void Task_DrawDefault(void);
void Task_Dtor(Task *task, int flags);
void Task_DtorTrap(void);
int Task_GetChild(Task *task, int n);
unsigned char Task_IsEnabled(Task *task);
int Task_ReturnFalse(void);
void Task_RunAll(void *a, void *b);
void Task_RunPriority(Task *task, int k, int id);
void Task_SendEvent(Task *task, int n);
void Task_SetEnabled(Task *task, unsigned char v);
void Task_SetPhase(ScreenState *screenState, int x);
void Task_SetPriority(Task *task, int arg1);
void Task_UpdateDefault(void);
#ifdef __cplusplus
void Task_SetState(ScreenState *state, MethodPtr v, bool b);
void Task_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
void Task_UpdatePriorityMask(Task *task, int id, bool on);
}
#endif

#endif
