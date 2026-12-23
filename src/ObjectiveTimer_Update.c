extern int g_ObjectiveTimerState;
extern int g_ObjectiveTimerCount;
extern int g_ObjectiveTimerLimit;
int ObjectiveTimer_IsPlayerMoving(void);
void Field_ShowObjective(void);
int func_088939A8(void);
void func_08893A0C(int);
void ObjectiveTimer_Update(void) {
    switch (g_ObjectiveTimerState) {
    case 0:
        g_ObjectiveTimerState = 1;
        break;
    case 1:
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0x3C;
        g_ObjectiveTimerState = 2;
        break;
    case 2:
        if (ObjectiveTimer_IsPlayerMoving()) {
            g_ObjectiveTimerState = 1;
            break;
        }
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        Field_ShowObjective();
        break;
    case 3:
        if (ObjectiveTimer_IsPlayerMoving()) {
            func_08893A0C(func_088939A8());
            g_ObjectiveTimerCount = 0;
            g_ObjectiveTimerLimit = 0x1E;
            g_ObjectiveTimerState = 4;
        }
        break;
    case 4:
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 5;
        break;
    case 5:
        g_ObjectiveTimerState = 1;
        break;
    case 6:
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0x5A;
        g_ObjectiveTimerState = 7;
        break;
    case 7:
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        {
            int x = func_088939A8();
            if (x) {
                func_08893A0C(x);
            }
            g_ObjectiveTimerCount = 0;
            g_ObjectiveTimerLimit = 0;
            g_ObjectiveTimerState = 1;
        }
        break;
    }
}
