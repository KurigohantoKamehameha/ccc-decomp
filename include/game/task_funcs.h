#ifndef GAME_TASK_FUNCS_H
#define GAME_TASK_FUNCS_H

struct Backlog;
struct Bpt;
struct MethodPtr;
struct Node;
struct ScreenState;
struct ScreenStateRef;
struct Task;

extern "C" {
void Task_DrawDefault(void);
void Task_Dtor(Task *task, int flags);
void Task_DtorTrap(void);
int Task_GetChild(void *lArg, int n);
unsigned char Task_IsEnabled(void *oArg);
int Task_ReturnFalse(void);
void Task_RunAll(void *a, void *b);
void Task_SetEnabled(Bpt *bpt, unsigned char v);
void Task_SetPhase(ScreenState *screenState, int x);
void Task_SetPriority(Backlog *backlog, int arg1);
void Task_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
void Task_UpdateDefault(void);
void Task_UpdatePriorityMask(Node *n, int id, bool on);
}

#endif
